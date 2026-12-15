# Shop web API

The craft shop page and the shop dashboard get all their data from the **shop's web server**: a FastAPI application, run separately from this firmware. This document describes exactly what the device expects from that server, so the server can be built, changed or tested against it.

*Code: [src/services/api_service.cpp](../src/services/api_service.cpp), [src/app/product_images.cpp](../src/app/product_images.cpp)*

- [Connection](#connection)
- [Endpoints used](#endpoints-used)
- [Product JSON](#product-json)
- [Order JSON](#order-json)
- [Product photos](#product-photos)
- [Errors](#errors)
- [When the device calls what](#when-the-device-calls-what)
- [Limits and known issues](#limits-and-known-issues)

---

## Connection

| | |
|---|---|
| Base URL | Set on the shop dashboard → Server → Edit, for example `http://192.168.1.10:8000`. Saved without a trailing slash. **Must start with `http://`**. |
| Authentication | **HTTP Basic**, with the login's **email** as user name and its password, on **every** request |
| Content type | `application/json` for request bodies |
| Timeouts | 8 s to connect, 8 s for the answer |
| Server docs | The FastAPI server documents itself at `<base>/api/redoc` |
| Network | The device must be on WiFi and able to reach the server (same LAN, or a routable address) |

## Endpoints used

| Method | Path | Used for | Success |
|---|---|---|---|
| `GET` | `/api/login` | Test the login; body may hold `name` and `email` of the user | 200 |
| `GET` | `/api/admin/products/` | All products, **inactive ones too** | 200, JSON array |
| `GET` | `/api/admin/products/{id}` | One product's latest version, before a stock change or save | 200, JSON object |
| `GET` | `/api/orders/` | All orders with their lines | 200, JSON array |
| `GET` | `/api/products/categories` | Category names (optional: without them the form uses the products' own categories) | 200, JSON array of strings |
| `POST` | `/api/products/` | Add a product | 200 or 201 |
| `PUT` | `/api/products/{id}` | Change a product, including its stock | 200 or 201 |
| `PATCH` | `/api/orders/{id}/status` | New order status, body `{"status": "completed"}` | 200 |
| `GET` | `/api/products/{id}/image` (or the product's `image` path) | Product photo, JPEG | 200 |

There is **no separate stock endpoint**. The device changes stock by reading the product, changing `stock` and sending the whole product back with `PUT`.

## Product JSON

What the device reads from the product endpoints and sends in `POST` / `PUT`:

```json
{
  "id": 12,
  "name": "Beaded bracelet",
  "category": "Jewellery",
  "maker": "Thandi M.",
  "description": "Hand-beaded in traditional Ndebele colours.",
  "image": "/api/products/12/image",
  "price": "85.00",
  "unitCost": "40.00",
  "stock": 14,
  "reorderThreshold": 5,
  "isCeremonialItem": false,
  "isMadeToOrder": false,
  "isActive": true
}
```

| Field | Read as | Sent as | Notes |
|---|---|---|---|
| `id` | int | (in the URL) | Missing on `POST` |
| `name` | string ≤ 63 | string | |
| `category` | string ≤ 31 | string | |
| `maker` | string ≤ 63 | string | Not editable on the device; sent back unchanged |
| `description` | string ≤ 511 | string | Not editable on the device; sent back unchanged |
| `image` | string ≤ 95 | – | Path on the server, or a full `http(s)://` URL. Empty → `/api/products/{id}/image` |
| `price` | `"85.00"`, `"581.5"` or number | string `"85.00"` | Rand, kept in cents on the device |
| `unitCost` | same | string | |
| `stock` | int | int | |
| `reorderThreshold` | int | int | "Reorder level" on the dashboard |
| `isCeremonialItem` | bool | bool | Not shown or editable on the device |
| `isMadeToOrder` | bool | bool | Shown as "Made to order" / "To order" |
| `isActive` | bool (default `true`) | bool | Inactive products are not shown in the shop |

Strings longer than the limit are cut off when read.

## Order JSON

From `GET /api/orders/`:

```json
{
  "id": 105,
  "name": "Sipho Dlamini",
  "created_at": "2026-12-09T14:21:07",
  "status": "pending",
  "products": [
    { "product_id": 12, "name": "Beaded bracelet", "price": "85.00", "quantity": 2 }
  ]
}
```

| Field | Notes |
|---|---|
| `id` | Orders are shown newest (highest id) first |
| `name` | Customer, ≤ 47 characters |
| `created_at` | Only the first 10 characters (`YYYY-MM-DD`) are kept |
| `status` | `pending`, `completed`, `returned`, `cancelled` (case-insensitive). Anything else is read as Pending. |
| `products[]` | The lines: `product_id`, `name`, `price` (each), `quantity` |

When the device changes a status it sends the status name in **lower case**: `{"status": "returned"}`. Whether that changes stock (for example a return putting items back) is up to the **server**.

## Product photos

- After every load, the device asks for the photo of every **active** product, one at a time, in the background.
- It uses the product's `image` field as the path (relative to the base URL, or a full URL). Without one, it uses `/api/products/{id}/image`.
- The answer must be a **baseline JPEG**. Progressive JPEGs and other formats are refused ("progressive JPEG, not supported", "not a JPEG").
- The device decodes it at the smallest JPEGDEC scale (1/2, 1/4 or 1/8) that is still at least 108 × 133, then makes two cover-cropped copies: 77 × 96 for the card and 108 × 133 for the popup.
- After that scaling the photo may be at most 1 048 576 pixels (1024 × 1024). Since the scale goes down to 1/8, photos up to about 8 000 × 8 000 work; larger ones are skipped ("too large"). Smaller photos (around 800 px on the long side) download and decode much faster.
- **404** means "no photo": not retried, the card shows a picture symbol.
- Other failures are retried up to 3 times per load.
- A downloaded photo is **kept until the device restarts**. Changing a photo on the server shows on the device after a restart.
- The Basic auth header is sent with photo requests too, even if the server does not need it.

## Errors

The device turns failures into short messages for the dashboard's terminal:

| Answer | Message |
|---|---|
| No connection / timeout | `Products: server not reachable (connection refused)` |
| 401 or 403 | `wrong email or password (HTTP 401)` |
| 4xx/5xx with FastAPI `{"detail": "..."}` | `Saving the product: <detail> (HTTP 422)` |
| 4xx/5xx with a validation list `{"detail": [{"msg": "..."}]}` | The first `msg` |
| Other | `the server answered HTTP 500` |
| Not a JSON array where one is expected | `Orders: unexpected answer (not a list)` |

Every request is logged with method, path, status, size and duration, for example:
`14:02:11 GET /api/admin/products/ -> 200, 38 KB in 412 ms`.

## When the device calls what

| Moment | Calls |
|---|---|
| Start-up, once WiFi has an IP and a login is saved | `GET /api/login`, then a full load, then photos |
| Server tab → Save / Test | `GET /api/login`, then a full load |
| Shop page opens (at most once a minute, not while busy) | Full load |
| Shop dashboard → reload | Full load |
| New stock / Adjust | `GET /api/admin/products/{id}`, `PUT /api/products/{id}`, full load |
| Save product (edit) | `GET /api/admin/products/{id}`, `PUT /api/products/{id}`, full load |
| Save product (new) | `POST /api/products/`, full load |
| Order status | `PATCH /api/orders/{id}/status`, full load |

A **full load** is `GET /api/admin/products/`, `GET /api/orders/`, `GET /api/products/categories`.

## Limits and known issues

| Limit / issue | Effect |
|---|---|
| 200 products, 300 orders, 1 500 order lines, 24 categories | Anything beyond is left out without a warning |
| **Plain HTTP only**, with Basic auth | The password travels unencrypted on the network. Use the device only on a trusted LAN, or put the server behind a VPN. |
| Description > 511 characters | Cut off when read. **Editing such a product on the device saves the shortened description back to the server.** The same applies to `maker` (63) and `name` (63). |
| Two people changing stock at the same moment | The device reads the latest stock right before changing it, which narrows the gap but does not remove it. The server has no version check. |
| Photo changed on the server | Shown after the device restarts |
| Orders | Only shown and given a new status. New orders are created by the shop's own system, not on the device. |
