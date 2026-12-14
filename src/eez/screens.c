#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

static const char *screen_names[] = { "HomePage", "UserListView", "UserCreation", "Chapters", "Roadmap", "Level1", "Level2", "TestingSensors", "ProfilePage", "ShopPage", "AIForecast", "TutorialAddUser", "TutorialEnergyOverview", "TutorialShop", "TutorialLevel", "AvatarShopPage", "ClearSensors" };
static const char *object_names[] = { "home_page", "user_list_view", "user_creation", "chapters", "roadmap", "level1", "level2", "testing_sensors", "profile_page", "shop_page", "ai_forecast", "tutorial_add_user", "tutorial_energy_overview", "tutorial_shop", "tutorial_level", "avatar_shop_page", "clear_sensors", "nav_bar_chapters", "nav_bar_chapters__obj0", "nav_bar_chapters__title", "nav_bar_chapters__back_pill", "nav_bar_chapters__back_icon", "nav_bar_chapters__back_label", "nav_bar_chapters__user_selection_pill", "nav_bar_chapters__user_selection_icon", "nav_bar_chapters__user_selection_label", "nav_bar_chapters__battery_image", "nav_bar_chapters__help_pill", "nav_bar_chapters__help_icon", "nav_bar_chapters__help_label", "nav_bar_chapters__coins_image", "nav_bar_chapters__battery_image_no_coins", "nav_bar_chapters__help_pill_no_coins", "nav_bar_chapters__help_icon_no_coins", "nav_bar_chapters__help_label_no_coins", "nav_bar_chapters__back_button", "nav_bar_chapters__battery_button", "nav_bar_chapters__help_button", "nav_bar_chapters__avatar_button", "nav_bar_chapters__avatar_image", "nav_bar_chapters__coins_button", "nav_bar_chapters__obj1", "nav_bar_chapters__battery_button_no_coins", "nav_bar_chapters__help_button_no_coins", "nav_bar_chapters__avatar_button_no_coins", "nav_bar_chapters__avatar_image_no_coins", "nav_bar_roadmap", "nav_bar_roadmap__obj0", "nav_bar_roadmap__title", "nav_bar_roadmap__back_pill", "nav_bar_roadmap__back_icon", "nav_bar_roadmap__back_label", "nav_bar_roadmap__user_selection_pill", "nav_bar_roadmap__user_selection_icon", "nav_bar_roadmap__user_selection_label", "nav_bar_roadmap__battery_image", "nav_bar_roadmap__help_pill", "nav_bar_roadmap__help_icon", "nav_bar_roadmap__help_label", "nav_bar_roadmap__coins_image", "nav_bar_roadmap__battery_image_no_coins", "nav_bar_roadmap__help_pill_no_coins", "nav_bar_roadmap__help_icon_no_coins", "nav_bar_roadmap__help_label_no_coins", "nav_bar_roadmap__back_button", "nav_bar_roadmap__battery_button", "nav_bar_roadmap__help_button", "nav_bar_roadmap__avatar_button", "nav_bar_roadmap__avatar_image", "nav_bar_roadmap__coins_button", "nav_bar_roadmap__obj1", "nav_bar_roadmap__battery_button_no_coins", "nav_bar_roadmap__help_button_no_coins", "nav_bar_roadmap__avatar_button_no_coins", "nav_bar_roadmap__avatar_image_no_coins", "level_point_1", "level_point_1__obj2", "level_point_1__level", "level_point_1__level_image", "level_point_1__level_done", "level_point_1__level_done_image", "level_point_1__level_ongoing", "level_point_1__level_ongoing_image", "level_point_2", "level_point_2__obj2", "level_point_2__level", "level_point_2__level_image", "level_point_2__level_done", "level_point_2__level_done_image", "level_point_2__level_ongoing", "level_point_2__level_ongoing_image", "level_point_3", "level_point_3__obj2", "level_point_3__level", "level_point_3__level_image", "level_point_3__level_done", "level_point_3__level_done_image", "level_point_3__level_ongoing", "level_point_3__level_ongoing_image", "level_point_4", "level_point_4__obj2", "level_point_4__level", "level_point_4__level_image", "level_point_4__level_done", "level_point_4__level_done_image", "level_point_4__level_ongoing", "level_point_4__level_ongoing_image", "level_point_5", "level_point_5__obj2", "level_point_5__level", "level_point_5__level_image", "level_point_5__level_done", "level_point_5__level_done_image", "level_point_5__level_ongoing", "level_point_5__level_ongoing_image", "level_point_6", "level_point_6__obj2", "level_point_6__level", "level_point_6__level_image", "level_point_6__level_done", "level_point_6__level_done_image", "level_point_6__level_ongoing", "level_point_6__level_ongoing_image", "level_point_7", "level_point_7__obj2", "level_point_7__level", "level_point_7__level_image", "level_point_7__level_done", "level_point_7__level_done_image", "level_point_7__level_ongoing", "level_point_7__level_ongoing_image", "level_point_8", "level_point_8__obj2", "level_point_8__level", "level_point_8__level_image", "level_point_8__level_done", "level_point_8__level_done_image", "level_point_8__level_ongoing", "level_point_8__level_ongoing_image", "level1_next", "level1_next__lvl1_complete_level_button", "level1_next__obj3", "nav_bar_level", "nav_bar_level__obj0", "nav_bar_level__title", "nav_bar_level__back_pill", "nav_bar_level__back_icon", "nav_bar_level__back_label", "nav_bar_level__user_selection_pill", "nav_bar_level__user_selection_icon", "nav_bar_level__user_selection_label", "nav_bar_level__battery_image", "nav_bar_level__help_pill", "nav_bar_level__help_icon", "nav_bar_level__help_label", "nav_bar_level__coins_image", "nav_bar_level__battery_image_no_coins", "nav_bar_level__help_pill_no_coins", "nav_bar_level__help_icon_no_coins", "nav_bar_level__help_label_no_coins", "nav_bar_level__back_button", "nav_bar_level__battery_button", "nav_bar_level__help_button", "nav_bar_level__avatar_button", "nav_bar_level__avatar_image", "nav_bar_level__coins_button", "nav_bar_level__obj1", "nav_bar_level__battery_button_no_coins", "nav_bar_level__help_button_no_coins", "nav_bar_level__avatar_button_no_coins", "nav_bar_level__avatar_image_no_coins", "obj0", "obj0__lvl1_complete_level_button", "obj0__obj3", "obj1", "obj1__lvl1_complete_level_button", "obj1__obj3", "nav_bar_profile", "nav_bar_profile__obj0", "nav_bar_profile__title", "nav_bar_profile__back_pill", "nav_bar_profile__back_icon", "nav_bar_profile__back_label", "nav_bar_profile__user_selection_pill", "nav_bar_profile__user_selection_icon", "nav_bar_profile__user_selection_label", "nav_bar_profile__battery_image", "nav_bar_profile__help_pill", "nav_bar_profile__help_icon", "nav_bar_profile__help_label", "nav_bar_profile__coins_image", "nav_bar_profile__battery_image_no_coins", "nav_bar_profile__help_pill_no_coins", "nav_bar_profile__help_icon_no_coins", "nav_bar_profile__help_label_no_coins", "nav_bar_profile__back_button", "nav_bar_profile__battery_button", "nav_bar_profile__help_button", "nav_bar_profile__avatar_button", "nav_bar_profile__avatar_image", "nav_bar_profile__coins_button", "nav_bar_profile__obj1", "nav_bar_profile__battery_button_no_coins", "nav_bar_profile__help_button_no_coins", "nav_bar_profile__avatar_button_no_coins", "nav_bar_profile__avatar_image_no_coins", "nav_bar_shop", "nav_bar_shop__obj0", "nav_bar_shop__title", "nav_bar_shop__back_pill", "nav_bar_shop__back_icon", "nav_bar_shop__back_label", "nav_bar_shop__user_selection_pill", "nav_bar_shop__user_selection_icon", "nav_bar_shop__user_selection_label", "nav_bar_shop__battery_image", "nav_bar_shop__help_pill", "nav_bar_shop__help_icon", "nav_bar_shop__help_label", "nav_bar_shop__coins_image", "nav_bar_shop__battery_image_no_coins", "nav_bar_shop__help_pill_no_coins", "nav_bar_shop__help_icon_no_coins", "nav_bar_shop__help_label_no_coins", "nav_bar_shop__back_button", "nav_bar_shop__battery_button", "nav_bar_shop__help_button", "nav_bar_shop__avatar_button", "nav_bar_shop__avatar_image", "nav_bar_shop__coins_button", "nav_bar_shop__obj1", "nav_bar_shop__battery_button_no_coins", "nav_bar_shop__help_button_no_coins", "nav_bar_shop__avatar_button_no_coins", "nav_bar_shop__avatar_image_no_coins", "nav_bar_ai_forecast", "nav_bar_ai_forecast__obj0", "nav_bar_ai_forecast__title", "nav_bar_ai_forecast__back_pill", "nav_bar_ai_forecast__back_icon", "nav_bar_ai_forecast__back_label", "nav_bar_ai_forecast__user_selection_pill", "nav_bar_ai_forecast__user_selection_icon", "nav_bar_ai_forecast__user_selection_label", "nav_bar_ai_forecast__battery_image", "nav_bar_ai_forecast__help_pill", "nav_bar_ai_forecast__help_icon", "nav_bar_ai_forecast__help_label", "nav_bar_ai_forecast__coins_image", "nav_bar_ai_forecast__battery_image_no_coins", "nav_bar_ai_forecast__help_pill_no_coins", "nav_bar_ai_forecast__help_icon_no_coins", "nav_bar_ai_forecast__help_label_no_coins", "nav_bar_ai_forecast__back_button", "nav_bar_ai_forecast__battery_button", "nav_bar_ai_forecast__help_button", "nav_bar_ai_forecast__avatar_button", "nav_bar_ai_forecast__avatar_image", "nav_bar_ai_forecast__coins_button", "nav_bar_ai_forecast__obj1", "nav_bar_ai_forecast__battery_button_no_coins", "nav_bar_ai_forecast__help_button_no_coins", "nav_bar_ai_forecast__avatar_button_no_coins", "nav_bar_ai_forecast__avatar_image_no_coins", "nav_bar_avatar_shop", "nav_bar_avatar_shop__obj0", "nav_bar_avatar_shop__title", "nav_bar_avatar_shop__back_pill", "nav_bar_avatar_shop__back_icon", "nav_bar_avatar_shop__back_label", "nav_bar_avatar_shop__user_selection_pill", "nav_bar_avatar_shop__user_selection_icon", "nav_bar_avatar_shop__user_selection_label", "nav_bar_avatar_shop__battery_image", "nav_bar_avatar_shop__help_pill", "nav_bar_avatar_shop__help_icon", "nav_bar_avatar_shop__help_label", "nav_bar_avatar_shop__coins_image", "nav_bar_avatar_shop__battery_image_no_coins", "nav_bar_avatar_shop__help_pill_no_coins", "nav_bar_avatar_shop__help_icon_no_coins", "nav_bar_avatar_shop__help_label_no_coins", "nav_bar_avatar_shop__back_button", "nav_bar_avatar_shop__battery_button", "nav_bar_avatar_shop__help_button", "nav_bar_avatar_shop__avatar_button", "nav_bar_avatar_shop__avatar_image", "nav_bar_avatar_shop__coins_button", "nav_bar_avatar_shop__obj1", "nav_bar_avatar_shop__battery_button_no_coins", "nav_bar_avatar_shop__help_button_no_coins", "nav_bar_avatar_shop__avatar_button_no_coins", "nav_bar_avatar_shop__avatar_image_no_coins", "avatar_shop_item_1", "avatar_shop_item_1__card", "avatar_shop_item_1__owned_badge", "avatar_shop_item_1__owned_label", "avatar_shop_item_2", "avatar_shop_item_2__card", "avatar_shop_item_2__owned_badge", "avatar_shop_item_2__owned_label", "avatar_shop_item_3", "avatar_shop_item_3__card", "avatar_shop_item_3__owned_badge", "avatar_shop_item_3__owned_label", "avatar_shop_item_4", "avatar_shop_item_4__card", "avatar_shop_item_4__owned_badge", "avatar_shop_item_4__owned_label", "avatar_shop_item_5", "avatar_shop_item_5__card", "avatar_shop_item_5__owned_badge", "avatar_shop_item_5__owned_label", "avatar_shop_item_6", "avatar_shop_item_6__card", "avatar_shop_item_6__owned_badge", "avatar_shop_item_6__owned_label", "avatar_shop_item_7", "avatar_shop_item_7__card", "avatar_shop_item_7__owned_badge", "avatar_shop_item_7__owned_label", "avatar_shop_item_8", "avatar_shop_item_8__card", "avatar_shop_item_8__owned_badge", "avatar_shop_item_8__owned_label", "avatar_shop_item_9", "avatar_shop_item_9__card", "avatar_shop_item_9__owned_badge", "avatar_shop_item_9__owned_label", "avatar_shop_item_10", "avatar_shop_item_10__card", "avatar_shop_item_10__owned_badge", "avatar_shop_item_10__owned_label", "avatar_shop_item_11", "avatar_shop_item_11__card", "avatar_shop_item_11__owned_badge", "avatar_shop_item_11__owned_label", "avatar_shop_item_12", "avatar_shop_item_12__card", "avatar_shop_item_12__owned_badge", "avatar_shop_item_12__owned_label", "nav_bar_clear_sensors", "nav_bar_clear_sensors__obj0", "nav_bar_clear_sensors__title", "nav_bar_clear_sensors__back_pill", "nav_bar_clear_sensors__back_icon", "nav_bar_clear_sensors__back_label", "nav_bar_clear_sensors__user_selection_pill", "nav_bar_clear_sensors__user_selection_icon", "nav_bar_clear_sensors__user_selection_label", "nav_bar_clear_sensors__battery_image", "nav_bar_clear_sensors__help_pill", "nav_bar_clear_sensors__help_icon", "nav_bar_clear_sensors__help_label", "nav_bar_clear_sensors__coins_image", "nav_bar_clear_sensors__battery_image_no_coins", "nav_bar_clear_sensors__help_pill_no_coins", "nav_bar_clear_sensors__help_icon_no_coins", "nav_bar_clear_sensors__help_label_no_coins", "nav_bar_clear_sensors__back_button", "nav_bar_clear_sensors__battery_button", "nav_bar_clear_sensors__help_button", "nav_bar_clear_sensors__avatar_button", "nav_bar_clear_sensors__avatar_image", "nav_bar_clear_sensors__coins_button", "nav_bar_clear_sensors__obj1", "nav_bar_clear_sensors__battery_button_no_coins", "nav_bar_clear_sensors__help_button_no_coins", "nav_bar_clear_sensors__avatar_button_no_coins", "nav_bar_clear_sensors__avatar_image_no_coins", "home_card", "home_title", "btn_start", "btn_start_icon", "btn_start_label", "btn_tutorial", "btn_tutorial_icon", "btn_tutorial_label", "btn_users", "btn_users_icon", "btn_users_label", "home_avatar_center", "home_name_center", "home_prev", "home_avatar_prev", "home_arrow_prev", "home_name_prev", "home_next", "home_avatar_next", "home_arrow_next", "home_name_next", "user_search_bar", "user_search_icon", "user_list_title", "add_user_button", "add_user_button_icon", "add_user_button_label", "user_search", "user_rows", "user_row_1", "user_row_1_avatar", "user_row_1_name", "user_row_1_arrow", "user_row_2", "user_row_2_avatar", "user_row_2_name", "user_row_2_arrow", "user_row_3", "user_row_3_avatar", "user_row_3_name", "user_row_3_arrow", "user_row_4", "user_row_4_avatar", "user_row_4_name", "user_row_4_arrow", "user_row_5", "user_row_5_avatar", "user_row_5_name", "user_row_5_arrow", "user_row_6", "user_row_6_avatar", "user_row_6_name", "user_row_6_arrow", "user_row_7", "user_row_7_avatar", "user_row_7_name", "user_row_7_arrow", "user_row_8", "user_row_8_avatar", "user_row_8_name", "user_row_8_arrow", "user_row_9", "user_row_9_avatar", "user_row_9_name", "user_row_9_arrow", "user_row_10", "user_row_10_avatar", "user_row_10_name", "user_row_10_arrow", "user_row_11", "user_row_11_avatar", "user_row_11_name", "user_row_11_arrow", "user_row_12", "user_row_12_avatar", "user_row_12_name", "user_row_12_arrow", "user_creation_background", "user_creation_name_title", "user_creation_avatar_title", "action_user_creation_avatar_1_1", "action_user_creation_avatar_2_2", "action_user_creation_avatar_3_3", "action_user_creation_avatar_4_4", "action_user_creation_avatar_5_5", "action_user_creation_avatar_6_6", "action_user_creation_avatar_7_7", "action_user_creation_avatar_8_8", "action_user_creation_avatar_9_9", "action_user_creation_cancel_10", "action_user_creation_cancel_10_icon", "action_user_creation_cancel_10_label", "action_user_creation_confirm_11", "action_user_creation_confirm_11_icon", "action_user_creation_confirm_11_label", "user_name_input", "chapter_background", "chapters_title", "chapters_subtitle", "chapter_1_name", "chapter_2_name", "chapter_3_name", "chapter_4_name", "chapter_1_view", "chapter_2_view", "chapter_3_view", "chapter_4_view", "obj2", "obj3", "obj4", "obj5", "obj6", "roadmap_background", "roadmap_title", "obj7", "level_label_1", "level_label_2", "level_label_3", "level_label_4", "level_label_5", "level_label_6", "level_label_7", "level_label_8", "obj8", "obj9", "lesson_step_0", "lesson_step_0_card_0", "lesson_step_0_pic_0", "lesson_step_0_pic_1", "lesson_step_clear", "lesson_step_clear_card_0", "lesson_step_clear_text", "lesson_clear_reader_1", "lesson_clear_reader_2", "lesson_clear_reader_3", "lesson_step_1", "lesson_step_1_card_0", "lesson_step_1_pic_0", "lesson_step_1_pic_1", "lesson_step_1_pic_2", "lesson_step_1_pic_3", "lesson_step_1_pic_4", "lesson_step_1_pic_5", "lesson_q1_house", "lesson_q1_lamp", "lesson_q1_sun", "lesson_step_2", "lesson_step_2_card_0", "lesson_step_2_pic_0", "lesson_step_2_pic_1", "lesson_step_2_pic_2", "lesson_step_2_pic_3", "lesson_step_2_pic_4", "lesson_step_3", "lesson_step_3_card_0", "lesson_step_3_pic_0", "lesson_step_3_pic_1", "lesson_step_4", "lesson_step_4_card_0", "lesson_step_4_pic_0", "lesson_step_4_pic_1", "lesson_step_5", "lesson_step_5_card_0", "lesson_step_5_pic_0", "lesson_step_5_pic_1", "lesson_step_6", "lesson_step_6_card_0", "lesson_step_6_pic_0", "lesson_step_6_pic_1", "lesson_step_6_pic_2", "lesson_step_6_pic_3", "lesson_step_6_pic_4", "lesson_step_6_pic_5", "lesson_q2_house", "lesson_q2_battery", "lesson_q2_lamp", "lesson_step_7", "lesson_step_7_card_0", "lesson_step_7_pic_0", "lesson_step_7_pic_1", "lesson_step_7_pic_2", "lesson_step_7_pic_3", "lesson_step_7_pic_4", "lesson_branch_1_0", "lesson_branch_1_0_card_0", "lesson_branch_1_0_pic_0", "lesson_branch_1_0_pic_1", "lesson_branch_1_1", "lesson_branch_1_1_card_0", "lesson_branch_1_1_pic_0", "lesson_branch_1_1_pic_1", "lesson_branch_1_2", "lesson_branch_1_2_card_0", "lesson_branch_1_2_pic_0", "lesson_branch_1_2_pic_1", "lesson_branch_1_3", "lesson_branch_1_3_card_0", "lesson_branch_1_3_pic_0", "lesson_branch_1_3_pic_1", "lesson_branch_2_0", "lesson_branch_2_0_card_0", "lesson_branch_2_0_pic_0", "lesson_branch_2_0_pic_1", "lesson_branch_2_1", "lesson_branch_2_1_card_0", "lesson_branch_2_1_pic_0", "lesson_branch_2_1_pic_1", "lesson_branch_2_2", "lesson_branch_2_2_card_0", "lesson_branch_2_2_pic_0", "lesson_branch_2_2_pic_1", "lesson_branch_2_3", "lesson_branch_2_3_card_0", "lesson_branch_2_3_pic_0", "lesson_branch_2_3_pic_1", "lesson_branch_3_0", "lesson_branch_3_0_card_0", "lesson_branch_3_0_pic_0", "lesson_branch_3_0_pic_1", "lesson_branch_3_1", "lesson_branch_3_1_card_0", "lesson_branch_3_1_pic_0", "lesson_branch_3_1_pic_1", "lesson_branch_3_2", "lesson_branch_3_2_card_0", "lesson_branch_3_2_pic_0", "lesson_branch_3_2_pic_1", "lesson_branch_3_3", "lesson_branch_3_3_card_0", "lesson_branch_3_3_pic_0", "lesson_branch_3_3_pic_1", "lesson_keep_up", "obj10", "profile_background", "profile_avatar_title", "profile_history_title", "profile_history_subtitle", "profile_day_1", "profile_day_2", "profile_day_3", "profile_day_4", "profile_day_5", "profile_day_6", "profile_day_7", "profile_chart_achieve", "profile_chart_days", "profile_outfit_title", "shop_button", "shop_button_icon", "shop_button_label", "avatar_shop_button", "avatar_shop_button_icon", "avatar_shop_button_label", "user_selection", "user_selection_icon", "user_selection_label", "profile_name", "profile_figure", "outfit_item_1", "outfit_item_2", "outfit_item_3", "outfit_item_4", "outfit_item_5", "outfit_item_6", "outfit_label_1", "outfit_label_2", "outfit_label_3", "outfit_label_4", "outfit_label_5", "outfit_label_6", "craft_shop_title", "craft_shop_subtitle", "shop_grid", "shop_overlay", "overlay_buy_wear", "product_title", "product_subtitle", "product_availability", "product_price_title", "overlay_item", "close_button", "obj11", "obj12", "obj13", "obj14", "ai_sessions_label", "obj15", "obj16", "obj17", "ai_battery_life_label", "obj18", "obj19", "battery_chart", "obj20", "obj21", "obj22", "chart_time_label_1", "chart_time_label_2", "chart_now_label", "chart_time_label_3", "chart_time_label_4", "forecast_learner_button", "obj23", "forecast_avatar_cover", "tutorial_add_user_card", "tutorial_add_user_frame", "tutorial_add_user_title", "tutorial_add_user_text_1", "tutorial_add_user_text_2", "tutorial_add_user_text_3", "tutorial_add_user_text_4", "tutorial_add_user_gif", "tutorial_add_user_next", "tutorial_add_user_next_icon", "tutorial_add_user_next_label", "tutorial_energy_overview_card", "tutorial_energy_overview_frame", "tutorial_energy_overview_title", "tutorial_energy_overview_text_1", "tutorial_energy_overview_text_2", "tutorial_energy_overview_text_3", "tutorial_energy_overview_text_4", "tutorial_energy_overview_gif", "tutorial_energy_overview_next", "tutorial_energy_overview_next_icon", "tutorial_energy_overview_next_label", "tutorial_shop_card", "tutorial_shop_frame", "tutorial_shop_title", "tutorial_shop_text_1", "tutorial_shop_text_2", "tutorial_shop_text_3", "tutorial_shop_gif", "tutorial_shop_next", "tutorial_shop_next_icon", "tutorial_shop_next_label", "tutorial_level_card", "tutorial_level_frame", "tutorial_level_title", "tutorial_level_text_1", "tutorial_level_text_2", "tutorial_level_text_3", "tutorial_level_text_4", "tutorial_level_gif", "tutorial_level_next", "tutorial_level_next_icon", "tutorial_level_next_label", "avatar_shop_background", "avatar_shop_title", "avatar_shop_subtitle", "avatar_shop_avatar_title", "avatar_shop_price_1", "avatar_shop_price_2", "avatar_shop_price_3", "avatar_shop_price_4", "avatar_shop_price_5", "avatar_shop_price_6", "avatar_shop_price_7", "avatar_shop_price_8", "avatar_shop_price_9", "avatar_shop_price_10", "avatar_shop_price_11", "avatar_shop_price_12", "avatar_shop_figure", "avatar_shop_overlay", "avatar_overlay_buy_wear", "buy_title", "buy_subtitle", "buy_balance", "buy_price_title", "buy_coins", "avatar_overlay_item", "avatar_overlay_action", "avatar_overlay_action_icon", "avatar_overlay_action_title", "avatar_overlay_action_detail", "avatar_close_button", "avatar_overlay_balance", "avatar_overlay_price", "clear_sensors_card", "clear_sensors_title", "clear_sensor_1_free", "clear_sensor_1_free_text", "clear_sensor_1_taken", "clear_sensor_1_tile", "clear_sensor_1_name", "clear_sensor_2_free", "clear_sensor_2_free_text", "clear_sensor_2_taken", "clear_sensor_2_tile", "clear_sensor_2_name", "clear_sensor_3_free", "clear_sensor_3_free_text", "clear_sensor_3_taken", "clear_sensor_3_tile", "clear_sensor_3_name", "clear_sensors_status" };

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_home_page_btn_start(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
    }
}

static void event_handler_cb_home_page_btn_tutorial(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 0, e);
    }
}

static void event_handler_cb_home_page_btn_users(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
}

static void event_handler_cb_user_list_view_add_user_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
}

static void event_handler_cb_user_list_view_user_rows(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 8, 0, e);
    }
}

static void event_handler_cb_user_creation_action_user_creation_cancel_10(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
}

static void event_handler_cb_user_creation_action_user_creation_confirm_11(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
}

static void event_handler_cb_chapters_obj2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
}

static void event_handler_cb_chapters_obj3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 0, e);
    }
}

static void event_handler_cb_chapters_obj4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 15, 0, e);
    }
}

static void event_handler_cb_chapters_obj5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
}

static void event_handler_cb_chapters_obj6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 17, 0, e);
    }
}

static void event_handler_cb_roadmap_obj7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
}

static void event_handler_cb_profile_page_shop_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
}

static void event_handler_cb_profile_page_avatar_shop_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
}

static void event_handler_cb_profile_page_user_selection(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 0, e);
    }
}

static void event_handler_cb_shop_page_close_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
}

static void event_handler_cb_ai_forecast_forecast_learner_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 0, e);
    }
}

static void event_handler_cb_tutorial_add_user_tutorial_add_user_next(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
}

static void event_handler_cb_tutorial_energy_overview_tutorial_energy_overview_next(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
}

static void event_handler_cb_tutorial_shop_tutorial_shop_next(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 8, 0, e);
    }
}

static void event_handler_cb_tutorial_level_tutorial_level_next(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
}

static void event_handler_cb_avatar_shop_page_avatar_close_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 44, 0, e);
    }
}

static void event_handler_cb_nav_bar_back_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 17, 0, e);
    }
}

static void event_handler_cb_nav_bar_battery_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 0, e);
    }
}

static void event_handler_cb_nav_bar_help_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
}

static void event_handler_cb_nav_bar_avatar_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 0, e);
    }
}

static void event_handler_cb_nav_bar_coins_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 0, e);
    }
}

static void event_handler_cb_nav_bar_battery_button_no_coins(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 24, 0, e);
    }
}

static void event_handler_cb_nav_bar_help_button_no_coins(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 25, 0, e);
    }
}

static void event_handler_cb_nav_bar_avatar_button_no_coins(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 26, 0, e);
    }
}

static void event_handler_cb_level_point_obj2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 1, 0, e);
    }
}

static void event_handler_cb_level_point_level(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)1;
        flowPropagateValueLVGLEvent(flowState, -1, 22, e);
    }
}

static void event_handler_cb_level_point_level_done(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, -1, 22, e);
    }
}

static void event_handler_cb_level_point_level_ongoing(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, -1, 22, e);
    }
}

static void event_handler_cb_complete_level_button_lvl1_complete_level_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_SINGLE_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 1, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, -1, 21, e);
    }
}

static void event_handler_cb_shop_item_card(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 1, 0, e);
    }
}

//
// Screens
//

void create_screen_home_page() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.home_page = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // home_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.home_card = obj;
            lv_obj_set_pos(obj, 80, 149);
            lv_obj_set_size(obj, 845, 364);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf1ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // home_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.home_title = obj;
            lv_obj_set_pos(obj, 81, 81);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d3024), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Choose a learner");
        }
        {
            // Btn_start
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.btn_start = obj;
            lv_obj_set_pos(obj, 381, 526);
            lv_obj_set_size(obj, 243, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_home_page_btn_start, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Btn_start_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.btn_start_icon = obj;
                    lv_obj_set_pos(obj, 22, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // Btn_start_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.btn_start_label = obj;
                    lv_obj_set_pos(obj, 73, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Start learning");
                }
            }
        }
        {
            // Btn_Tutorial
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.btn_tutorial = obj;
            lv_obj_set_pos(obj, 673, 96);
            lv_obj_set_size(obj, 120, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_home_page_btn_tutorial, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Btn_Tutorial_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.btn_tutorial_icon = obj;
                    lv_obj_set_pos(obj, 19, 10);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // Btn_Tutorial_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.btn_tutorial_label = obj;
                    lv_obj_set_pos(obj, 42, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Tutorial");
                }
            }
        }
        {
            // Btn_Users
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.btn_users = obj;
            lv_obj_set_pos(obj, 805, 96);
            lv_obj_set_size(obj, 120, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_home_page_btn_users, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf1ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xddd5c3), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Btn_Users_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.btn_users_icon = obj;
                    lv_obj_set_pos(obj, 16, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // Btn_Users_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.btn_users_label = obj;
                    lv_obj_set_pos(obj, 42, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1f2b1c), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Users");
                }
            }
        }
        {
            // home_avatar_center
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.home_avatar_center = obj;
            lv_obj_set_pos(obj, 398, 203);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // home_name_center
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.home_name_center = obj;
            lv_obj_set_pos(obj, 253, 428);
            lv_obj_set_size(obj, 500, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // home_prev
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.home_prev = obj;
            lv_obj_set_pos(obj, 175, 266);
            lv_obj_set_size(obj, 111, 153);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_opa(obj, 30, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // home_avatar_prev
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.home_avatar_prev = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // home_arrow_prev
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.home_arrow_prev = obj;
                    lv_obj_set_pos(obj, 8, 128);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // home_name_prev
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.home_name_prev = obj;
                    lv_obj_set_pos(obj, 34, 129);
                    lv_obj_set_size(obj, 76, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // home_next
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.home_next = obj;
            lv_obj_set_pos(obj, 719, 266);
            lv_obj_set_size(obj, 111, 153);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_opa(obj, 30, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // home_avatar_next
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.home_avatar_next = obj;
                    lv_obj_set_pos(obj, 21, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // home_arrow_next
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.home_arrow_next = obj;
                    lv_obj_set_pos(obj, 7, 128);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // home_name_next
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.home_name_next = obj;
                    lv_obj_set_pos(obj, 34, 129);
                    lv_obj_set_size(obj, 76, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_home_page();
}

void delete_screen_home_page() {
    lv_obj_delete(objects.home_page);
    objects.home_page = 0;
    objects.home_card = 0;
    objects.home_title = 0;
    objects.btn_start = 0;
    objects.btn_start_icon = 0;
    objects.btn_start_label = 0;
    objects.btn_tutorial = 0;
    objects.btn_tutorial_icon = 0;
    objects.btn_tutorial_label = 0;
    objects.btn_users = 0;
    objects.btn_users_icon = 0;
    objects.btn_users_label = 0;
    objects.home_avatar_center = 0;
    objects.home_name_center = 0;
    objects.home_prev = 0;
    objects.home_avatar_prev = 0;
    objects.home_arrow_prev = 0;
    objects.home_name_prev = 0;
    objects.home_next = 0;
    objects.home_avatar_next = 0;
    objects.home_arrow_next = 0;
    objects.home_name_next = 0;
    deletePageFlowState(0);
}

void tick_screen_home_page() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
}

void create_screen_user_list_view() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.user_list_view = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // user_search_bar
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.user_search_bar = obj;
            lv_obj_set_pos(obj, 90, 119);
            lv_obj_set_size(obj, 845, 36);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf1ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // user_search_icon
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.user_search_icon = obj;
            lv_obj_set_pos(obj, 101, 127);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // user_list_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.user_list_title = obj;
            lv_obj_set_pos(obj, 81, 81);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1e2e22), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Choose a learner");
        }
        {
            // add_user_button
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.add_user_button = obj;
            lv_obj_set_pos(obj, 808, 71);
            lv_obj_set_size(obj, 127, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_user_list_view_add_user_button, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // add_user_button_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.add_user_button_icon = obj;
                    lv_obj_set_pos(obj, 9, 9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // add_user_button_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.add_user_button_label = obj;
                    lv_obj_set_pos(obj, 34, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Add user");
                }
            }
        }
        {
            // user_search
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.user_search = obj;
            lv_obj_set_pos(obj, 90, 119);
            lv_obj_set_size(obj, 845, 36);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "Search learner");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 42, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // user_rows
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.user_rows = obj;
            lv_obj_set_pos(obj, 90, 171);
            lv_obj_set_size(obj, 845, 357);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_user_list_view_user_rows, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // user_row_1
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_1 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_1_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_1_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_1_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_1_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_1_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_1_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_2
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_2 = obj;
                    lv_obj_set_pos(obj, 433, 0);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_2_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_2_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_2_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_2_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_2_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_2_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_3
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_3 = obj;
                    lv_obj_set_pos(obj, 0, 61);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_3_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_3_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_3_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_3_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_3_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_3_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_4
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_4 = obj;
                    lv_obj_set_pos(obj, 433, 61);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_4_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_4_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_4_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_4_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_4_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_4_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_5
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_5 = obj;
                    lv_obj_set_pos(obj, 0, 122);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_5_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_5_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_5_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_5_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_5_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_5_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_6
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_6 = obj;
                    lv_obj_set_pos(obj, 433, 122);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_6_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_6_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_6_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_6_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_6_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_6_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_7
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_7 = obj;
                    lv_obj_set_pos(obj, 0, 182);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_7_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_7_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_7_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_7_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_7_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_7_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_8
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_8 = obj;
                    lv_obj_set_pos(obj, 433, 182);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_8_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_8_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_8_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_8_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_8_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_8_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_9
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_9 = obj;
                    lv_obj_set_pos(obj, 0, 243);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_9_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_9_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_9_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_9_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_9_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_9_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_10
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_10 = obj;
                    lv_obj_set_pos(obj, 433, 243);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_10_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_10_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_10_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_10_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_10_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_10_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_11
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_11 = obj;
                    lv_obj_set_pos(obj, 0, 304);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_11_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_11_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_11_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_11_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_11_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_11_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // user_row_12
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.user_row_12 = obj;
                    lv_obj_set_pos(obj, 433, 304);
                    lv_obj_set_size(obj, 412, 53);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user_row_12_avatar
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_12_avatar = obj;
                            lv_obj_set_pos(obj, 11, 6);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user_row_12_name
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.user_row_12_name = obj;
                            lv_obj_set_pos(obj, 69, 17);
                            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // user_row_12_arrow
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.user_row_12_arrow = obj;
                            lv_obj_set_pos(obj, 377, 16);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_user_list_view();
}

void delete_screen_user_list_view() {
    lv_obj_delete(objects.user_list_view);
    objects.user_list_view = 0;
    objects.user_search_bar = 0;
    objects.user_search_icon = 0;
    objects.user_list_title = 0;
    objects.add_user_button = 0;
    objects.add_user_button_icon = 0;
    objects.add_user_button_label = 0;
    objects.user_search = 0;
    objects.user_rows = 0;
    objects.user_row_1 = 0;
    objects.user_row_1_avatar = 0;
    objects.user_row_1_name = 0;
    objects.user_row_1_arrow = 0;
    objects.user_row_2 = 0;
    objects.user_row_2_avatar = 0;
    objects.user_row_2_name = 0;
    objects.user_row_2_arrow = 0;
    objects.user_row_3 = 0;
    objects.user_row_3_avatar = 0;
    objects.user_row_3_name = 0;
    objects.user_row_3_arrow = 0;
    objects.user_row_4 = 0;
    objects.user_row_4_avatar = 0;
    objects.user_row_4_name = 0;
    objects.user_row_4_arrow = 0;
    objects.user_row_5 = 0;
    objects.user_row_5_avatar = 0;
    objects.user_row_5_name = 0;
    objects.user_row_5_arrow = 0;
    objects.user_row_6 = 0;
    objects.user_row_6_avatar = 0;
    objects.user_row_6_name = 0;
    objects.user_row_6_arrow = 0;
    objects.user_row_7 = 0;
    objects.user_row_7_avatar = 0;
    objects.user_row_7_name = 0;
    objects.user_row_7_arrow = 0;
    objects.user_row_8 = 0;
    objects.user_row_8_avatar = 0;
    objects.user_row_8_name = 0;
    objects.user_row_8_arrow = 0;
    objects.user_row_9 = 0;
    objects.user_row_9_avatar = 0;
    objects.user_row_9_name = 0;
    objects.user_row_9_arrow = 0;
    objects.user_row_10 = 0;
    objects.user_row_10_avatar = 0;
    objects.user_row_10_name = 0;
    objects.user_row_10_arrow = 0;
    objects.user_row_11 = 0;
    objects.user_row_11_avatar = 0;
    objects.user_row_11_name = 0;
    objects.user_row_11_arrow = 0;
    objects.user_row_12 = 0;
    objects.user_row_12_avatar = 0;
    objects.user_row_12_name = 0;
    objects.user_row_12_arrow = 0;
    deletePageFlowState(1);
}

void tick_screen_user_list_view() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
}

void create_screen_user_creation() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.user_creation = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // user-creation-background
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.user_creation_background = obj;
            lv_obj_set_pos(obj, 49, 62);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // user_creation_name_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.user_creation_name_title = obj;
            lv_obj_set_pos(obj, 51, 50);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1c2f23), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_25, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Your name");
        }
        {
            // user_creation_avatar_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.user_creation_avatar_title = obj;
            lv_obj_set_pos(obj, 358, 50);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1c2f23), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_25, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Choose avatar");
        }
        {
            // action_user_creation_avatar_1_1
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_1_1 = obj;
            lv_obj_set_pos(obj, 357, 176);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_2_2
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_2_2 = obj;
            lv_obj_set_pos(obj, 530, 176);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_3_3
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_3_3 = obj;
            lv_obj_set_pos(obj, 703, 176);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_4_4
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_4_4 = obj;
            lv_obj_set_pos(obj, 357, 262);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_5_5
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_5_5 = obj;
            lv_obj_set_pos(obj, 530, 262);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_6_6
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_6_6 = obj;
            lv_obj_set_pos(obj, 703, 262);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_7_7
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_7_7 = obj;
            lv_obj_set_pos(obj, 357, 349);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_8_8
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_8_8 = obj;
            lv_obj_set_pos(obj, 530, 349);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_avatar_9_9
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_avatar_9_9 = obj;
            lv_obj_set_pos(obj, 703, 349);
            lv_obj_set_size(obj, 161, 75);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_pad_left(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // action_user_creation_cancel_10
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_cancel_10 = obj;
            lv_obj_set_pos(obj, 518, 491);
            lv_obj_set_size(obj, 219, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_user_creation_action_user_creation_cancel_10, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf1ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xddd5c3), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // action_user_creation_cancel_10_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.action_user_creation_cancel_10_icon = obj;
                    lv_obj_set_pos(obj, 17, 13);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // action_user_creation_cancel_10_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.action_user_creation_cancel_10_label = obj;
                    lv_obj_set_pos(obj, 37, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1f2b1c), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Cancel");
                }
            }
        }
        {
            // action_user_creation_confirm_11
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.action_user_creation_confirm_11 = obj;
            lv_obj_set_pos(obj, 754, 491);
            lv_obj_set_size(obj, 219, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_user_creation_action_user_creation_confirm_11, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_outline_pad(obj, 2, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_opa(obj, 102, LV_PART_MAIN | LV_STATE_DISABLED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // action_user_creation_confirm_11_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.action_user_creation_confirm_11_icon = obj;
                    lv_obj_set_pos(obj, 16, 13);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // action_user_creation_confirm_11_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.action_user_creation_confirm_11_label = obj;
                    lv_obj_set_pos(obj, 37, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Confirm");
                }
            }
        }
        {
            // user_name_input
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.user_name_input = obj;
            lv_obj_set_pos(obj, 51, 103);
            lv_obj_set_size(obj, 219, 46);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "Enter name");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 14, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_user_creation();
}

void delete_screen_user_creation() {
    lv_obj_delete(objects.user_creation);
    objects.user_creation = 0;
    objects.user_creation_background = 0;
    objects.user_creation_name_title = 0;
    objects.user_creation_avatar_title = 0;
    objects.action_user_creation_avatar_1_1 = 0;
    objects.action_user_creation_avatar_2_2 = 0;
    objects.action_user_creation_avatar_3_3 = 0;
    objects.action_user_creation_avatar_4_4 = 0;
    objects.action_user_creation_avatar_5_5 = 0;
    objects.action_user_creation_avatar_6_6 = 0;
    objects.action_user_creation_avatar_7_7 = 0;
    objects.action_user_creation_avatar_8_8 = 0;
    objects.action_user_creation_avatar_9_9 = 0;
    objects.action_user_creation_cancel_10 = 0;
    objects.action_user_creation_cancel_10_icon = 0;
    objects.action_user_creation_cancel_10_label = 0;
    objects.action_user_creation_confirm_11 = 0;
    objects.action_user_creation_confirm_11_icon = 0;
    objects.action_user_creation_confirm_11_label = 0;
    objects.user_name_input = 0;
    deletePageFlowState(2);
}

void tick_screen_user_creation() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
}

void create_screen_chapters() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.chapters = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // chapter-background
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.chapter_background = obj;
            lv_obj_set_pos(obj, 70, 116);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // chapters_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapters_title = obj;
            lv_obj_set_pos(obj, 25, 81);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1c2c21), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Choose a chapter");
        }
        {
            // chapters_subtitle
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapters_subtitle = obj;
            lv_obj_set_pos(obj, 24, 107);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xa6a69d), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Choose a chapter, then follow its lesson roadmap.");
        }
        {
            // chapter_1_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_1_name = obj;
            lv_obj_set_pos(obj, 108, 264);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x232c20), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Micro grid care");
        }
        {
            // chapter_2_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_2_name = obj;
            lv_obj_set_pos(obj, 533, 263);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x212c1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Renewable energy");
        }
        {
            // chapter_3_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_3_name = obj;
            lv_obj_set_pos(obj, 108, 481);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x212d1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "How a micro grid works");
        }
        {
            // chapter_4_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_4_name = obj;
            lv_obj_set_pos(obj, 533, 481);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x212e1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Electrical basics");
        }
        {
            // chapter_1_view
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_1_view = obj;
            lv_obj_set_pos(obj, 144, 298);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x383c30), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "View lessons");
        }
        {
            // chapter_2_view
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_2_view = obj;
            lv_obj_set_pos(obj, 569, 297);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3b4134), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "View lessons");
        }
        {
            // chapter_3_view
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_3_view = obj;
            lv_obj_set_pos(obj, 144, 515);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3b4133), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "View lessons");
        }
        {
            // chapter_4_view
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.chapter_4_view = obj;
            lv_obj_set_pos(obj, 569, 515);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3c3e30), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "View lessons");
        }
        {
            // NavBarChapters
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_chapters = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 12), 18);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj2 = obj;
            lv_obj_set_pos(obj, 97, 125);
            lv_obj_set_size(obj, 404, 202);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_chapters_obj2, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj3 = obj;
            lv_obj_set_pos(obj, 522, 125);
            lv_obj_set_size(obj, 404, 202);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_chapters_obj3, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 97, 343);
            lv_obj_set_size(obj, 404, 202);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_chapters_obj4, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj5 = obj;
            lv_obj_set_pos(obj, 522, 343);
            lv_obj_set_size(obj, 404, 202);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_chapters_obj5, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj6 = obj;
            lv_obj_set_pos(obj, 48, 11);
            lv_obj_set_size(obj, 155, 45);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_chapters_obj6, LV_EVENT_ALL, flowState);
        }
    }
    
    tick_screen_chapters();
}

void delete_screen_chapters() {
    lv_obj_delete(objects.chapters);
    objects.chapters = 0;
    objects.chapter_background = 0;
    objects.chapters_title = 0;
    objects.chapters_subtitle = 0;
    objects.chapter_1_name = 0;
    objects.chapter_2_name = 0;
    objects.chapter_3_name = 0;
    objects.chapter_4_name = 0;
    objects.chapter_1_view = 0;
    objects.chapter_2_view = 0;
    objects.chapter_3_view = 0;
    objects.chapter_4_view = 0;
    objects.nav_bar_chapters = 0;
    objects.obj2 = 0;
    objects.obj3 = 0;
    objects.obj4 = 0;
    objects.obj5 = 0;
    objects.obj6 = 0;
    deletePageFlowState(3);
}

void tick_screen_chapters() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 12), 18);
}

void create_screen_roadmap() {
    void *flowState = getFlowState(0, 4);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.roadmap = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7f0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // roadmap-background
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.roadmap_background = obj;
            lv_obj_set_pos(obj, 127, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // roadmap_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.roadmap_title = obj;
            lv_obj_set_pos(obj, 56, 79);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d2c21), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Your learning journey");
        }
        {
            // NavBarRoadmap
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_roadmap = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 3), 47);
        }
        {
            // LevelPoint_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_1 = obj;
            lv_obj_set_pos(obj, 108, 130);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 4), 76);
        }
        {
            // LevelPoint_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_2 = obj;
            lv_obj_set_pos(obj, 276, 205);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 5), 84);
        }
        {
            // LevelPoint_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_3 = obj;
            lv_obj_set_pos(obj, 500, 172);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 6), 92);
        }
        {
            // LevelPoint_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_4 = obj;
            lv_obj_set_pos(obj, 724, 182);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 7), 100);
        }
        {
            // LevelPoint_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_5 = obj;
            lv_obj_set_pos(obj, 777, 326);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 8), 108);
        }
        {
            // LevelPoint_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_6 = obj;
            lv_obj_set_pos(obj, 551, 373);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 9), 116);
        }
        {
            // LevelPoint_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_7 = obj;
            lv_obj_set_pos(obj, 349, 340);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 10), 124);
        }
        {
            // LevelPoint_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level_point_8 = obj;
            lv_obj_set_pos(obj, 108, 387);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_level_point(obj, getFlowState(flowState, 11), 132);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj7 = obj;
            lv_obj_set_pos(obj, 48, 13);
            lv_obj_set_size(obj, 75, 40);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_roadmap_obj7, LV_EVENT_ALL, flowState);
        }
        {
            // level_label_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_1 = obj;
            lv_obj_set_pos(obj, 92, 228);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_2 = obj;
            lv_obj_set_pos(obj, 256, 306);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_3 = obj;
            lv_obj_set_pos(obj, 479, 278);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_4 = obj;
            lv_obj_set_pos(obj, 672, 284);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_5 = obj;
            lv_obj_set_pos(obj, 803, 432);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_6 = obj;
            lv_obj_set_pos(obj, 529, 474);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_7 = obj;
            lv_obj_set_pos(obj, 329, 445);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // level_label_8
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_label_8 = obj;
            lv_obj_set_pos(obj, 88, 493);
            lv_obj_set_size(obj, 120, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x090502), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_roadmap();
}

void delete_screen_roadmap() {
    lv_obj_delete(objects.roadmap);
    objects.roadmap = 0;
    objects.roadmap_background = 0;
    objects.roadmap_title = 0;
    objects.nav_bar_roadmap = 0;
    objects.level_point_1 = 0;
    objects.level_point_2 = 0;
    objects.level_point_3 = 0;
    objects.level_point_4 = 0;
    objects.level_point_5 = 0;
    objects.level_point_6 = 0;
    objects.level_point_7 = 0;
    objects.level_point_8 = 0;
    objects.obj7 = 0;
    objects.level_label_1 = 0;
    objects.level_label_2 = 0;
    objects.level_label_3 = 0;
    objects.level_label_4 = 0;
    objects.level_label_5 = 0;
    objects.level_label_6 = 0;
    objects.level_label_7 = 0;
    objects.level_label_8 = 0;
    deletePageFlowState(4);
}

void tick_screen_roadmap() {
    void *flowState = getFlowState(0, 4);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 3), 47);
    tick_user_widget_level_point(getFlowState(flowState, 4), 76);
    tick_user_widget_level_point(getFlowState(flowState, 5), 84);
    tick_user_widget_level_point(getFlowState(flowState, 6), 92);
    tick_user_widget_level_point(getFlowState(flowState, 7), 100);
    tick_user_widget_level_point(getFlowState(flowState, 8), 108);
    tick_user_widget_level_point(getFlowState(flowState, 9), 116);
    tick_user_widget_level_point(getFlowState(flowState, 10), 124);
    tick_user_widget_level_point(getFlowState(flowState, 11), 132);
    {
        const char *new_val = evalTextProperty(flowState, 13, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_1;
            lv_label_set_text(objects.level_label_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 14, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_2;
            lv_label_set_text(objects.level_label_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 15, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_3;
            lv_label_set_text(objects.level_label_3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 16, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_4;
            lv_label_set_text(objects.level_label_4, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 17, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_5);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_5;
            lv_label_set_text(objects.level_label_5, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 18, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_6);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_6;
            lv_label_set_text(objects.level_label_6, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 19, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_7);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_7;
            lv_label_set_text(objects.level_label_7, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 20, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.level_label_8);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.level_label_8;
            lv_label_set_text(objects.level_label_8, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_level1() {
    void *flowState = getFlowState(0, 5);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.level1 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj10 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj8 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffc3c3), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj9 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x841515), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // lesson_step_0
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_0 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_0_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_0_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_0_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_0_pic_0 = obj;
                    lv_obj_set_pos(obj, 268, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "You have no battery left!");
                }
                {
                    // lesson_step_0_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_0_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 300);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_clear
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_clear = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_clear_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_clear_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_clear_text
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_clear_text = obj;
                    lv_obj_set_pos(obj, 206, 168);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Take all the tiles off the readers!");
                }
                {
                    // lesson_clear_reader_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_clear_reader_1 = obj;
                    lv_obj_set_pos(obj, 122, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_clear_reader_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_clear_reader_2 = obj;
                    lv_obj_set_pos(obj, 430, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_clear_reader_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_clear_reader_3 = obj;
                    lv_obj_set_pos(obj, 757, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_1_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_1_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_1_pic_0
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_1_pic_0 = obj;
                    lv_obj_set_pos(obj, 345, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_1_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_1_pic_1 = obj;
                    lv_obj_set_pos(obj, 664, 323);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_1_pic_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_1_pic_2 = obj;
                    lv_obj_set_pos(obj, 122, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_1_pic_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_1_pic_3 = obj;
                    lv_obj_set_pos(obj, 757, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_1_pic_4
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_1_pic_4 = obj;
                    lv_obj_set_pos(obj, 430, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_1_pic_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_1_pic_5 = obj;
                    lv_obj_set_pos(obj, 143, 164);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "What do you need to charge a battery?");
                }
                {
                    // lesson_q1_house
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q1_house = obj;
                    lv_obj_set_pos(obj, 588, 442);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_q1_lamp
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q1_lamp = obj;
                    lv_obj_set_pos(obj, 486, 443);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_q1_sun
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q1_sun = obj;
                    lv_obj_set_pos(obj, 384, 443);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_2 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_2_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_2_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_2_pic_0
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_2_pic_0 = obj;
                    lv_obj_set_pos(obj, 345, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_2_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_2_pic_1 = obj;
                    lv_obj_set_pos(obj, 664, 323);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_2_pic_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_2_pic_2 = obj;
                    lv_obj_set_pos(obj, 122, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_2_pic_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_2_pic_3 = obj;
                    lv_obj_set_pos(obj, 757, 248);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_2_pic_4
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_2_pic_4 = obj;
                    lv_obj_set_pos(obj, 430, 247);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_3 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_3_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_3_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_3_pic_0
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_3_pic_0 = obj;
                    lv_obj_set_pos(obj, 429, 300);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_3_pic_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_3_pic_1 = obj;
                    lv_obj_set_pos(obj, 260, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x030100), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your battery is charging...");
                }
            }
        }
        {
            // lesson_step_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_4 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_4_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_4_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_4_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_4_pic_0 = obj;
                    lv_obj_set_pos(obj, 205, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x030100), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your battery is charging more...");
                }
                {
                    // lesson_step_4_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_4_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 325);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_5 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_5_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_5_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_5_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_5_pic_0 = obj;
                    lv_obj_set_pos(obj, 326, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your battery is full!");
                }
                {
                    // lesson_step_5_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_5_pic_1 = obj;
                    lv_obj_set_pos(obj, 429, 300);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_6 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_6_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_6_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_6_pic_0
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_6_pic_0 = obj;
                    lv_obj_set_pos(obj, 328, 323);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_6_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_6_pic_1 = obj;
                    lv_obj_set_pos(obj, 621, 331);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_6_pic_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_6_pic_2 = obj;
                    lv_obj_set_pos(obj, 692, 256);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_6_pic_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_6_pic_3 = obj;
                    lv_obj_set_pos(obj, 406, 256);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_6_pic_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_step_6_pic_4 = obj;
                    lv_obj_set_pos(obj, 100, 168);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "What would you use your battery charge for?");
                }
                {
                    // lesson_step_6_pic_5
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_6_pic_5 = obj;
                    lv_obj_set_pos(obj, 115, 256);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_q2_house
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q2_house = obj;
                    lv_obj_set_pos(obj, 836, 438);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_q2_battery
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q2_battery = obj;
                    lv_obj_set_pos(obj, 632, 439);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_q2_lamp
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_q2_lamp = obj;
                    lv_obj_set_pos(obj, 734, 439);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_step_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_step_7 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_step_7_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_step_7_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_step_7_pic_0
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_7_pic_0 = obj;
                    lv_obj_set_pos(obj, 345, 316);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_7_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_7_pic_1 = obj;
                    lv_obj_set_pos(obj, 664, 324);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_7_pic_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_7_pic_2 = obj;
                    lv_obj_set_pos(obj, 446, 249);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_7_pic_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_7_pic_3 = obj;
                    lv_obj_set_pos(obj, 134, 249);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // lesson_step_7_pic_4
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_step_7_pic_4 = obj;
                    lv_obj_set_pos(obj, 759, 249);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_1_0
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_1_0 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_1_0_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_1_0_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_1_0_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_1_0_pic_0 = obj;
                    lv_obj_set_pos(obj, 293, 188);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x030100), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "The battery is charged");
                }
                {
                    // lesson_branch_1_0_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_1_0_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_1_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_1_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_1_1_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_1_1_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_1_1_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_1_1_pic_0 = obj;
                    lv_obj_set_pos(obj, 334, 188);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x030100), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "And stays charged");
                }
                {
                    // lesson_branch_1_1_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_1_1_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_1_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_1_2 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_1_2_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_1_2_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_1_2_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_1_2_pic_0 = obj;
                    lv_obj_set_pos(obj, 289, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Until you need to use it");
                }
                {
                    // lesson_branch_1_2_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_1_2_pic_1 = obj;
                    lv_obj_set_pos(obj, 429, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_1_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_1_3 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_1_3_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_1_3_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_1_3_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_1_3_pic_0 = obj;
                    lv_obj_set_pos(obj, 229, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "But you will have energy left!");
                }
                {
                    // lesson_branch_1_3_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_1_3_pic_1 = obj;
                    lv_obj_set_pos(obj, 429, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_2_0
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_2_0 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_2_0_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_2_0_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_2_0_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_2_0_pic_0 = obj;
                    lv_obj_set_pos(obj, 308, 188);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "You turn on the lamp");
                }
                {
                    // lesson_branch_2_0_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_2_0_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_2_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_2_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_2_1_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_2_1_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_2_1_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_2_1_pic_0 = obj;
                    lv_obj_set_pos(obj, 360, 192);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your house is lit");
                }
                {
                    // lesson_branch_2_1_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_2_1_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_2_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_2_2 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_2_2_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_2_2_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_2_2_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_2_2_pic_0 = obj;
                    lv_obj_set_pos(obj, 260, 170);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_line_space(obj, 9, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "But your battery will slowly\nget more empty....");
                }
                {
                    // lesson_branch_2_2_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_2_2_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_2_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_2_3 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_2_3_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_2_3_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_2_3_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_2_3_pic_0 = obj;
                    lv_obj_set_pos(obj, 261, 170);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_line_space(obj, 9, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "And you will not have much\nenergy left...");
                }
                {
                    // lesson_branch_2_3_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_2_3_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_3_0
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_3_0 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_3_0_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_3_0_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_3_0_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_3_0_pic_0 = obj;
                    lv_obj_set_pos(obj, 233, 187);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "You power your whole house");
                }
                {
                    // lesson_branch_3_0_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_3_0_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_3_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_3_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_3_1_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_3_1_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_3_1_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_3_1_pic_0 = obj;
                    lv_obj_set_pos(obj, 336, 180);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your airco, tv and\nstove can be used");
                }
                {
                    // lesson_branch_3_1_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_3_1_pic_1 = obj;
                    lv_obj_set_pos(obj, 394, 279);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_3_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_3_2 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_3_2_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_3_2_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_3_2_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_3_2_pic_0 = obj;
                    lv_obj_set_pos(obj, 146, 197);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "But your battery will be empty soon...");
                }
                {
                    // lesson_branch_3_2_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_3_2_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // lesson_branch_3_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.lesson_branch_3_3 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lesson_branch_3_3_card_0
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.lesson_branch_3_3_card_0 = obj;
                    lv_obj_set_pos(obj, 62, 116);
                    lv_obj_set_size(obj, 900, 430);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // lesson_branch_3_3_pic_0
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lesson_branch_3_3_pic_0 = obj;
                    lv_obj_set_pos(obj, 254, 170);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "And you will not be able to\npower your house...");
                }
                {
                    // lesson_branch_3_3_pic_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.lesson_branch_3_3_pic_1 = obj;
                    lv_obj_set_pos(obj, 430, 315);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
            }
        }
        {
            // level1_next
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.level1_next = obj;
            lv_obj_set_pos(obj, 842, 486);
            lv_obj_set_size(obj, 150, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_complete_level_button(obj, getFlowState(flowState, 110), 140);
        }
        {
            // NavBarLevel
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_level = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 111), 143);
        }
        {
            // lesson_keep_up
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.lesson_keep_up = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
    }
    
    tick_screen_level1();
}

void delete_screen_level1() {
    lv_obj_delete(objects.level1);
    objects.level1 = 0;
    objects.obj10 = 0;
    objects.obj8 = 0;
    objects.obj9 = 0;
    objects.lesson_step_0 = 0;
    objects.lesson_step_0_card_0 = 0;
    objects.lesson_step_0_pic_0 = 0;
    objects.lesson_step_0_pic_1 = 0;
    objects.lesson_step_clear = 0;
    objects.lesson_step_clear_card_0 = 0;
    objects.lesson_step_clear_text = 0;
    objects.lesson_clear_reader_1 = 0;
    objects.lesson_clear_reader_2 = 0;
    objects.lesson_clear_reader_3 = 0;
    objects.lesson_step_1 = 0;
    objects.lesson_step_1_card_0 = 0;
    objects.lesson_step_1_pic_0 = 0;
    objects.lesson_step_1_pic_1 = 0;
    objects.lesson_step_1_pic_2 = 0;
    objects.lesson_step_1_pic_3 = 0;
    objects.lesson_step_1_pic_4 = 0;
    objects.lesson_step_1_pic_5 = 0;
    objects.lesson_q1_house = 0;
    objects.lesson_q1_lamp = 0;
    objects.lesson_q1_sun = 0;
    objects.lesson_step_2 = 0;
    objects.lesson_step_2_card_0 = 0;
    objects.lesson_step_2_pic_0 = 0;
    objects.lesson_step_2_pic_1 = 0;
    objects.lesson_step_2_pic_2 = 0;
    objects.lesson_step_2_pic_3 = 0;
    objects.lesson_step_2_pic_4 = 0;
    objects.lesson_step_3 = 0;
    objects.lesson_step_3_card_0 = 0;
    objects.lesson_step_3_pic_0 = 0;
    objects.lesson_step_3_pic_1 = 0;
    objects.lesson_step_4 = 0;
    objects.lesson_step_4_card_0 = 0;
    objects.lesson_step_4_pic_0 = 0;
    objects.lesson_step_4_pic_1 = 0;
    objects.lesson_step_5 = 0;
    objects.lesson_step_5_card_0 = 0;
    objects.lesson_step_5_pic_0 = 0;
    objects.lesson_step_5_pic_1 = 0;
    objects.lesson_step_6 = 0;
    objects.lesson_step_6_card_0 = 0;
    objects.lesson_step_6_pic_0 = 0;
    objects.lesson_step_6_pic_1 = 0;
    objects.lesson_step_6_pic_2 = 0;
    objects.lesson_step_6_pic_3 = 0;
    objects.lesson_step_6_pic_4 = 0;
    objects.lesson_step_6_pic_5 = 0;
    objects.lesson_q2_house = 0;
    objects.lesson_q2_battery = 0;
    objects.lesson_q2_lamp = 0;
    objects.lesson_step_7 = 0;
    objects.lesson_step_7_card_0 = 0;
    objects.lesson_step_7_pic_0 = 0;
    objects.lesson_step_7_pic_1 = 0;
    objects.lesson_step_7_pic_2 = 0;
    objects.lesson_step_7_pic_3 = 0;
    objects.lesson_step_7_pic_4 = 0;
    objects.lesson_branch_1_0 = 0;
    objects.lesson_branch_1_0_card_0 = 0;
    objects.lesson_branch_1_0_pic_0 = 0;
    objects.lesson_branch_1_0_pic_1 = 0;
    objects.lesson_branch_1_1 = 0;
    objects.lesson_branch_1_1_card_0 = 0;
    objects.lesson_branch_1_1_pic_0 = 0;
    objects.lesson_branch_1_1_pic_1 = 0;
    objects.lesson_branch_1_2 = 0;
    objects.lesson_branch_1_2_card_0 = 0;
    objects.lesson_branch_1_2_pic_0 = 0;
    objects.lesson_branch_1_2_pic_1 = 0;
    objects.lesson_branch_1_3 = 0;
    objects.lesson_branch_1_3_card_0 = 0;
    objects.lesson_branch_1_3_pic_0 = 0;
    objects.lesson_branch_1_3_pic_1 = 0;
    objects.lesson_branch_2_0 = 0;
    objects.lesson_branch_2_0_card_0 = 0;
    objects.lesson_branch_2_0_pic_0 = 0;
    objects.lesson_branch_2_0_pic_1 = 0;
    objects.lesson_branch_2_1 = 0;
    objects.lesson_branch_2_1_card_0 = 0;
    objects.lesson_branch_2_1_pic_0 = 0;
    objects.lesson_branch_2_1_pic_1 = 0;
    objects.lesson_branch_2_2 = 0;
    objects.lesson_branch_2_2_card_0 = 0;
    objects.lesson_branch_2_2_pic_0 = 0;
    objects.lesson_branch_2_2_pic_1 = 0;
    objects.lesson_branch_2_3 = 0;
    objects.lesson_branch_2_3_card_0 = 0;
    objects.lesson_branch_2_3_pic_0 = 0;
    objects.lesson_branch_2_3_pic_1 = 0;
    objects.lesson_branch_3_0 = 0;
    objects.lesson_branch_3_0_card_0 = 0;
    objects.lesson_branch_3_0_pic_0 = 0;
    objects.lesson_branch_3_0_pic_1 = 0;
    objects.lesson_branch_3_1 = 0;
    objects.lesson_branch_3_1_card_0 = 0;
    objects.lesson_branch_3_1_pic_0 = 0;
    objects.lesson_branch_3_1_pic_1 = 0;
    objects.lesson_branch_3_2 = 0;
    objects.lesson_branch_3_2_card_0 = 0;
    objects.lesson_branch_3_2_pic_0 = 0;
    objects.lesson_branch_3_2_pic_1 = 0;
    objects.lesson_branch_3_3 = 0;
    objects.lesson_branch_3_3_card_0 = 0;
    objects.lesson_branch_3_3_pic_0 = 0;
    objects.lesson_branch_3_3_pic_1 = 0;
    objects.level1_next = 0;
    objects.nav_bar_level = 0;
    objects.lesson_keep_up = 0;
    deletePageFlowState(5);
}

void tick_screen_level1() {
    void *flowState = getFlowState(0, 5);
    (void)flowState;
    {
        bool new_val = evalBooleanProperty(flowState, 0, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.obj10, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj10;
            if (new_val) {
                lv_obj_add_flag(objects.obj10, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.obj10, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 2, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.obj8, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj8;
            if (new_val) {
                lv_obj_add_flag(objects.obj8, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.obj8, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 3, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.obj9, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj9;
            if (new_val) {
                lv_obj_add_flag(objects.obj9, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.obj9, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 4, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_0, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_0;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_0, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_0, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 8, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_clear, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_clear;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_clear, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_clear, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 14, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_1, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_1;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_1, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_1, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 25, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_2, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_2;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_2, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_2, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 32, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_3, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_3;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_3, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_3, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 36, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_4, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_4;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_4, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_4, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 40, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_5, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_5;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_5, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_5, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 44, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_6, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_6;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_6, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_6, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 55, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_step_7, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_step_7;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_step_7, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_step_7, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 62, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_1_0, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_1_0;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_1_0, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_1_0, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 66, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_1_1, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_1_1;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_1_1, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_1_1, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 70, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_1_2, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_1_2;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_1_2, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_1_2, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 74, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_1_3, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_1_3;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_1_3, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_1_3, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 78, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_2_0, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_2_0;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_2_0, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_2_0, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 82, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_2_1, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_2_1;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_2_1, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_2_1, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 86, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_2_2, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_2_2;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_2_2, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_2_2, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 90, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_2_3, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_2_3;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_2_3, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_2_3, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 94, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_3_0, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_3_0;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_3_0, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_3_0, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 98, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_3_1, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_3_1;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_3_1, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_3_1, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 102, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_3_2, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_3_2;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_3_2, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_3_2, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 106, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.lesson_branch_3_3, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.lesson_branch_3_3;
            if (new_val) {
                lv_obj_add_flag(objects.lesson_branch_3_3, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.lesson_branch_3_3, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    tick_user_widget_complete_level_button(getFlowState(flowState, 110), 140);
    tick_user_widget_nav_bar(getFlowState(flowState, 111), 143);
}

void create_screen_level2() {
    void *flowState = getFlowState(0, 6);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.level2 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 874, 500);
            lv_obj_set_size(obj, 150, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_complete_level_button(obj, getFlowState(flowState, 0), 172);
        }
    }
    
    tick_screen_level2();
}

void delete_screen_level2() {
    lv_obj_delete(objects.level2);
    objects.level2 = 0;
    objects.obj0 = 0;
    deletePageFlowState(6);
}

void tick_screen_level2() {
    void *flowState = getFlowState(0, 6);
    (void)flowState;
    tick_user_widget_complete_level_button(getFlowState(flowState, 0), 172);
}

void create_screen_testing_sensors() {
    void *flowState = getFlowState(0, 7);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.testing_sensors = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 229, 201);
            lv_obj_set_size(obj, 100, 50);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "solar panel");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 170, 151);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text_static(obj, "click here to see how much the \nsolar panel is producing right now!");
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 645, 201);
            lv_obj_set_size(obj, 100, 50);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "solar panel");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 586, 151);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text_static(obj, "click here to see how much the \nsolar panel is producing right now!");
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj1 = obj;
            lv_obj_set_pos(obj, 735, 446);
            lv_obj_set_size(obj, 150, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_complete_level_button(obj, getFlowState(flowState, 7), 175);
        }
    }
    
    tick_screen_testing_sensors();
}

void delete_screen_testing_sensors() {
    lv_obj_delete(objects.testing_sensors);
    objects.testing_sensors = 0;
    objects.obj1 = 0;
    deletePageFlowState(7);
}

void tick_screen_testing_sensors() {
    void *flowState = getFlowState(0, 7);
    (void)flowState;
    tick_user_widget_complete_level_button(getFlowState(flowState, 7), 175);
}

void create_screen_profile_page() {
    void *flowState = getFlowState(0, 8);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.profile_page = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // profile-background
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.profile_background = obj;
            lv_obj_set_pos(obj, 95, 177);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // profile_avatar_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_avatar_title = obj;
            lv_obj_set_pos(obj, 213, 198);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x212e1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Your avatar");
        }
        {
            // profile_history_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_history_title = obj;
            lv_obj_set_pos(obj, 476, 204);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x202e20), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Activity History");
        }
        {
            // profile_history_subtitle
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_history_subtitle = obj;
            lv_obj_set_pos(obj, 476, 228);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x969488), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Recent milestones and checks.");
        }
        {
            // profile_day_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_1 = obj;
            lv_obj_set_pos(obj, 490, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x282d1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 1");
        }
        {
            // profile_day_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_2 = obj;
            lv_obj_set_pos(obj, 548, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x2f3327), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 2");
        }
        {
            // profile_day_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_3 = obj;
            lv_obj_set_pos(obj, 608, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x2f3627), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 3");
        }
        {
            // profile_day_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_4 = obj;
            lv_obj_set_pos(obj, 667, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x292f21), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 4");
        }
        {
            // profile_day_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_5 = obj;
            lv_obj_set_pos(obj, 727, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x384033), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 5");
        }
        {
            // profile_day_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_6 = obj;
            lv_obj_set_pos(obj, 787, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x2a2e21), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 6");
        }
        {
            // profile_day_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_day_7 = obj;
            lv_obj_set_pos(obj, 846, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x34392d), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Day 7");
        }
        {
            // profile_chart_achieve
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_chart_achieve = obj;
            lv_obj_set_pos(obj, 462, 343);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x34382c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Achieve");
        }
        {
            // profile_chart_days
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_chart_days = obj;
            lv_obj_set_pos(obj, 500, 371);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x494f43), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_9, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Days");
        }
        {
            // profile_outfit_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_outfit_title = obj;
            lv_obj_set_pos(obj, 476, 433);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x212d1f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Outfit preview");
        }
        {
            // NavBarProfile
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_profile = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 15), 178);
        }
        {
            // shop-button
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.shop_button = obj;
            lv_obj_set_pos(obj, 490, 100);
            lv_obj_set_size(obj, 125, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_profile_page_shop_button, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // shop_button_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.shop_button_icon = obj;
                    lv_obj_set_pos(obj, 15, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // shop_button_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.shop_button_label = obj;
                    lv_obj_set_pos(obj, 35, 13);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Craft shop");
                }
            }
        }
        {
            // avatar-shop-button
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.avatar_shop_button = obj;
            lv_obj_set_pos(obj, 631, 100);
            lv_obj_set_size(obj, 134, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_profile_page_avatar_shop_button, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // avatar_shop_button_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.avatar_shop_button_icon = obj;
                    lv_obj_set_pos(obj, 15, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // avatar_shop_button_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.avatar_shop_button_label = obj;
                    lv_obj_set_pos(obj, 35, 13);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Avatar shop");
                }
            }
        }
        {
            // user-selection
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.user_selection = obj;
            lv_obj_set_pos(obj, 797, 100);
            lv_obj_set_size(obj, 130, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_profile_page_user_selection, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf3ca5e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x46613a), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xddb54c), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // user_selection_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.user_selection_icon = obj;
                    lv_obj_set_pos(obj, 11, 9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // user_selection_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.user_selection_label = obj;
                    lv_obj_set_pos(obj, 31, 10);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1f2b1c), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "User selection");
                }
            }
        }
        {
            // profile_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.profile_name = obj;
            lv_obj_set_pos(obj, 97, 100);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // profile_figure
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.profile_figure = obj;
            lv_obj_set_pos(obj, 165, 238);
            lv_obj_set_size(obj, 200, 300);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // outfit_item_1
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_1 = obj;
            lv_obj_set_pos(obj, 485, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_item_2
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_2 = obj;
            lv_obj_set_pos(obj, 557, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_item_3
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_3 = obj;
            lv_obj_set_pos(obj, 629, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_item_4
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_4 = obj;
            lv_obj_set_pos(obj, 701, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_item_5
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_5 = obj;
            lv_obj_set_pos(obj, 773, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_item_6
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.outfit_item_6 = obj;
            lv_obj_set_pos(obj, 845, 458);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // outfit_label_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_1 = obj;
            lv_obj_set_pos(obj, 475, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Hat");
        }
        {
            // outfit_label_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_2 = obj;
            lv_obj_set_pos(obj, 547, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Necklace");
        }
        {
            // outfit_label_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_3 = obj;
            lv_obj_set_pos(obj, 619, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Bag");
        }
        {
            // outfit_label_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_4 = obj;
            lv_obj_set_pos(obj, 691, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Shirt");
        }
        {
            // outfit_label_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_5 = obj;
            lv_obj_set_pos(obj, 763, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Scarf");
        }
        {
            // outfit_label_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.outfit_label_6 = obj;
            lv_obj_set_pos(obj, 835, 528);
            lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Shoes");
        }
    }
    
    tick_screen_profile_page();
}

void delete_screen_profile_page() {
    lv_obj_delete(objects.profile_page);
    objects.profile_page = 0;
    objects.profile_background = 0;
    objects.profile_avatar_title = 0;
    objects.profile_history_title = 0;
    objects.profile_history_subtitle = 0;
    objects.profile_day_1 = 0;
    objects.profile_day_2 = 0;
    objects.profile_day_3 = 0;
    objects.profile_day_4 = 0;
    objects.profile_day_5 = 0;
    objects.profile_day_6 = 0;
    objects.profile_day_7 = 0;
    objects.profile_chart_achieve = 0;
    objects.profile_chart_days = 0;
    objects.profile_outfit_title = 0;
    objects.nav_bar_profile = 0;
    objects.shop_button = 0;
    objects.shop_button_icon = 0;
    objects.shop_button_label = 0;
    objects.avatar_shop_button = 0;
    objects.avatar_shop_button_icon = 0;
    objects.avatar_shop_button_label = 0;
    objects.user_selection = 0;
    objects.user_selection_icon = 0;
    objects.user_selection_label = 0;
    objects.profile_name = 0;
    objects.profile_figure = 0;
    objects.outfit_item_1 = 0;
    objects.outfit_item_2 = 0;
    objects.outfit_item_3 = 0;
    objects.outfit_item_4 = 0;
    objects.outfit_item_5 = 0;
    objects.outfit_item_6 = 0;
    objects.outfit_label_1 = 0;
    objects.outfit_label_2 = 0;
    objects.outfit_label_3 = 0;
    objects.outfit_label_4 = 0;
    objects.outfit_label_5 = 0;
    objects.outfit_label_6 = 0;
    deletePageFlowState(8);
}

void tick_screen_profile_page() {
    void *flowState = getFlowState(0, 8);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 15), 178);
}

void create_screen_shop_page() {
    void *flowState = getFlowState(0, 9);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.shop_page = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7f0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // craft_shop_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.craft_shop_title = obj;
            lv_obj_set_pos(obj, 60, 96);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1a251b), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Ndebele craft shop");
        }
        {
            // craft_shop_subtitle
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.craft_shop_subtitle = obj;
            lv_obj_set_pos(obj, 59, 125);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x8c8a83), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Handmade by artists from our community. Tap a product to see more.");
        }
        {
            // NavBarShop
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_shop = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 3), 207);
        }
        {
            // shop_grid
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.shop_grid = obj;
            lv_obj_set_pos(obj, 48, 150);
            lv_obj_set_size(obj, 928, 440);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // shop_overlay
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.shop_overlay = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // overlay-buy-wear
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.overlay_buy_wear = obj;
                    lv_obj_set_pos(obj, 230, 18);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // product_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.product_title = obj;
                    lv_obj_set_pos(obj, 356, 68);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x192d21), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Product");
                }
                {
                    // product_subtitle
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.product_subtitle = obj;
                    lv_obj_set_pos(obj, 356, 99);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x8b8a85), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Details of the selected product");
                }
                {
                    // product_availability
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.product_availability = obj;
                    lv_obj_set_pos(obj, 294, 430);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x8c8b82), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Availability");
                }
                {
                    // product_price_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.product_price_title = obj;
                    lv_obj_set_pos(obj, 698, 431);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x8b8a81), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Price");
                }
                {
                    // overlay_item
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.overlay_item = obj;
                    lv_obj_set_pos(obj, 458, 175);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // close_button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.close_button = obj;
                    lv_obj_set_pos(obj, 690, 64);
                    lv_obj_set_size(obj, 48, 48);
                    lv_obj_add_event_cb(obj, event_handler_cb_shop_page_close_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                }
            }
        }
    }
    
    tick_screen_shop_page();
}

void delete_screen_shop_page() {
    lv_obj_delete(objects.shop_page);
    objects.shop_page = 0;
    objects.craft_shop_title = 0;
    objects.craft_shop_subtitle = 0;
    objects.nav_bar_shop = 0;
    objects.shop_grid = 0;
    objects.shop_overlay = 0;
    objects.overlay_buy_wear = 0;
    objects.product_title = 0;
    objects.product_subtitle = 0;
    objects.product_availability = 0;
    objects.product_price_title = 0;
    objects.overlay_item = 0;
    objects.close_button = 0;
    deletePageFlowState(9);
}

void tick_screen_shop_page() {
    void *flowState = getFlowState(0, 9);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 3), 207);
    {
        bool new_val = evalBooleanProperty(flowState, 5, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.shop_overlay, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.shop_overlay;
            if (new_val) {
                lv_obj_add_flag(objects.shop_overlay, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.shop_overlay, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_ai_forecast() {
    void *flowState = getFlowState(0, 10);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.ai_forecast = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ef), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // NavBarAIForecast
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_ai_forecast = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 0), 236);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj11 = obj;
            lv_obj_set_pos(obj, 56, 78);
            lv_obj_set_size(obj, 500, LV_SIZE_CONTENT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Good Day! Let's plan your energy");
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj12 = obj;
            lv_obj_set_pos(obj, 65, 173);
            lv_obj_set_size(obj, 260, 145);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xc4cdbe), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj13 = obj;
                    lv_obj_set_pos(obj, 17, 12);
                    lv_obj_set_size(obj, 236, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Sessions possible");
                }
                {
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.obj14 = obj;
                    lv_obj_set_pos(obj, 97, 54);
                    lv_obj_set_size(obj, 66, 66);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xa6f45d), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // ai_sessions_label
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.ai_sessions_label = obj;
                            lv_obj_set_pos(obj, 0, 8);
                            lv_obj_set_size(obj, 66, LV_SIZE_CONTENT);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_48, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                    }
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj15 = obj;
            lv_obj_set_pos(obj, 65, 344);
            lv_obj_set_size(obj, 260, 170);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xc4cdbe), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj16 = obj;
                    lv_obj_set_pos(obj, 17, 12);
                    lv_obj_set_size(obj, 236, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Remaining battery life");
                }
                {
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.obj17 = obj;
                    lv_obj_set_pos(obj, 20, 79);
                    lv_obj_set_size(obj, 220, 66);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xf4c95d), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // ai_battery_life_label
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.ai_battery_life_label = obj;
                            lv_obj_set_pos(obj, 0, 8);
                            lv_obj_set_size(obj, 220, LV_SIZE_CONTENT);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_48, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                    }
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj18 = obj;
            lv_obj_set_pos(obj, 394, 173);
            lv_obj_set_size(obj, 500, LV_SIZE_CONTENT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Battery history & prediction in %");
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj19 = obj;
            lv_obj_set_pos(obj, 389, 222);
            lv_obj_set_size(obj, 548, 292);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xc4cdbe), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // battery_chart
                    lv_obj_t *obj = lv_chart_create(parent_obj);
                    objects.battery_chart = obj;
                    lv_obj_set_pos(obj, 24, 47);
                    lv_obj_set_size(obj, 500, 187);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xc4cdbe), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_width(obj, 4, LV_PART_ITEMS | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.obj20 = obj;
                    lv_obj_set_pos(obj, 18, 234);
                    lv_obj_set_size(obj, 512, 1);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x6b6b6b), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.obj21 = obj;
                    lv_obj_set_pos(obj, 267, 40);
                    lv_obj_set_size(obj, 1, 195);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x6b6b6b), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj22 = obj;
                    lv_obj_set_pos(obj, 272, 22);
                    lv_obj_set_size(obj, 60, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "100%");
                }
                {
                    // chart_time_label_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.chart_time_label_1 = obj;
                    lv_obj_set_pos(obj, 9, 259);
                    lv_obj_set_size(obj, 62, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "09:00");
                }
                {
                    // chart_time_label_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.chart_time_label_2 = obj;
                    lv_obj_set_pos(obj, 124, 259);
                    lv_obj_set_size(obj, 62, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "10:00");
                }
                {
                    // chart_now_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.chart_now_label = obj;
                    lv_obj_set_pos(obj, 236, 238);
                    lv_obj_set_size(obj, 62, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "now\n10:55");
                }
                {
                    // chart_time_label_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.chart_time_label_3 = obj;
                    lv_obj_set_pos(obj, 353, 259);
                    lv_obj_set_size(obj, 62, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "12:00");
                }
                {
                    // chart_time_label_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.chart_time_label_4 = obj;
                    lv_obj_set_pos(obj, 467, 259);
                    lv_obj_set_size(obj, 62, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "13:00");
                }
            }
        }
        {
            // forecast_learner_button
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.forecast_learner_button = obj;
            lv_obj_set_pos(obj, 48, 13);
            lv_obj_set_size(obj, 170, 40);
            lv_obj_add_event_cb(obj, event_handler_cb_ai_forecast_forecast_learner_button, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xd3e0c4), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj23 = obj;
                    lv_obj_set_pos(obj, 0, 11);
                    lv_obj_set_size(obj, 170, LV_SIZE_CONTENT);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Choose learner ");
                }
            }
        }
        {
            // forecast_avatar_cover
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.forecast_avatar_cover = obj;
            lv_obj_set_pos(obj, 944, 6);
            lv_obj_set_size(obj, 56, 54);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7f0), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_ai_forecast();
}

void delete_screen_ai_forecast() {
    lv_obj_delete(objects.ai_forecast);
    objects.ai_forecast = 0;
    objects.nav_bar_ai_forecast = 0;
    objects.obj11 = 0;
    objects.obj12 = 0;
    objects.obj13 = 0;
    objects.obj14 = 0;
    objects.ai_sessions_label = 0;
    objects.obj15 = 0;
    objects.obj16 = 0;
    objects.obj17 = 0;
    objects.ai_battery_life_label = 0;
    objects.obj18 = 0;
    objects.obj19 = 0;
    objects.battery_chart = 0;
    objects.obj20 = 0;
    objects.obj21 = 0;
    objects.obj22 = 0;
    objects.chart_time_label_1 = 0;
    objects.chart_time_label_2 = 0;
    objects.chart_now_label = 0;
    objects.chart_time_label_3 = 0;
    objects.chart_time_label_4 = 0;
    objects.forecast_learner_button = 0;
    objects.obj23 = 0;
    objects.forecast_avatar_cover = 0;
    deletePageFlowState(10);
}

void tick_screen_ai_forecast() {
    void *flowState = getFlowState(0, 10);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 0), 236);
    {
        const char *new_val = evalTextProperty(flowState, 6, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.ai_sessions_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.ai_sessions_label;
            lv_label_set_text(objects.ai_sessions_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 10, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.ai_battery_life_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.ai_battery_life_label;
            lv_label_set_text(objects.ai_battery_life_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 22, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.forecast_learner_button, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.forecast_learner_button;
            if (new_val) {
                lv_obj_add_flag(objects.forecast_learner_button, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.forecast_learner_button, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 24, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.forecast_avatar_cover, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.forecast_avatar_cover;
            if (new_val) {
                lv_obj_add_flag(objects.forecast_avatar_cover, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.forecast_avatar_cover, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_tutorial_add_user() {
    void *flowState = getFlowState(0, 11);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.tutorial_add_user = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tutorial_add_user_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_add_user_card = obj;
            lv_obj_set_pos(obj, 34, 121);
            lv_obj_set_size(obj, 684, 410);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfefefc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_add_user_frame
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_add_user_frame = obj;
            lv_obj_set_pos(obj, 45, 132);
            lv_obj_set_size(obj, 663, 388);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_add_user_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_add_user_title = obj;
            lv_obj_set_pos(obj, 56, 77);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d3126), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Tutorial - Add a User");
        }
        {
            // tutorial_add_user_text_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_add_user_text_1 = obj;
            lv_obj_set_pos(obj, 752, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "To add an user you have to be\nlogged out. On the screen where\nyou can change the user, click on\nthe top right button “Users”.");
        }
        {
            // tutorial_add_user_text_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_add_user_text_2 = obj;
            lv_obj_set_pos(obj, 752, 244);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "This opens a page with all the\nusers. There you can click on\n“Add User”.");
        }
        {
            // tutorial_add_user_text_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_add_user_text_3 = obj;
            lv_obj_set_pos(obj, 752, 334);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Enter a name and choose an\nAvatar. Otherwise you cannot\nsave the User.");
        }
        {
            // tutorial_add_user_text_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_add_user_text_4 = obj;
            lv_obj_set_pos(obj, 752, 424);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Now you are ready to learn and\ncustomize your Profile.");
        }
        {
            // tutorial_add_user_gif
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_add_user_gif = obj;
            lv_obj_set_pos(obj, 46, 133);
            lv_obj_set_size(obj, 661, 386);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        }
        {
            // tutorial_add_user_next
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.tutorial_add_user_next = obj;
            lv_obj_set_pos(obj, 752, 494);
            lv_obj_set_size(obj, 242, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_tutorial_add_user_tutorial_add_user_next, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // tutorial_add_user_next_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.tutorial_add_user_next_icon = obj;
                    lv_obj_set_pos(obj, 151, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // tutorial_add_user_next_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.tutorial_add_user_next_label = obj;
                    lv_obj_set_pos(obj, 106, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Next");
                }
            }
        }
    }
    
    tick_screen_tutorial_add_user();
}

void delete_screen_tutorial_add_user() {
    lv_obj_delete(objects.tutorial_add_user);
    objects.tutorial_add_user = 0;
    objects.tutorial_add_user_card = 0;
    objects.tutorial_add_user_frame = 0;
    objects.tutorial_add_user_title = 0;
    objects.tutorial_add_user_text_1 = 0;
    objects.tutorial_add_user_text_2 = 0;
    objects.tutorial_add_user_text_3 = 0;
    objects.tutorial_add_user_text_4 = 0;
    objects.tutorial_add_user_gif = 0;
    objects.tutorial_add_user_next = 0;
    objects.tutorial_add_user_next_icon = 0;
    objects.tutorial_add_user_next_label = 0;
    deletePageFlowState(11);
}

void tick_screen_tutorial_add_user() {
    void *flowState = getFlowState(0, 11);
    (void)flowState;
}

void create_screen_tutorial_energy_overview() {
    void *flowState = getFlowState(0, 12);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.tutorial_energy_overview = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tutorial_energy_overview_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_energy_overview_card = obj;
            lv_obj_set_pos(obj, 34, 121);
            lv_obj_set_size(obj, 684, 410);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfefefc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_energy_overview_frame
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_energy_overview_frame = obj;
            lv_obj_set_pos(obj, 45, 132);
            lv_obj_set_size(obj, 663, 388);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_energy_overview_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_energy_overview_title = obj;
            lv_obj_set_pos(obj, 56, 77);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d3226), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Tutorial - Energy Overview");
        }
        {
            // tutorial_energy_overview_text_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_energy_overview_text_1 = obj;
            lv_obj_set_pos(obj, 752, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Click on the battery icon to enter\nthe Energy Overview.");
        }
        {
            // tutorial_energy_overview_text_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_energy_overview_text_2 = obj;
            lv_obj_set_pos(obj, 752, 200);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "There you can see the latest\nuser-specific stats.");
        }
        {
            // tutorial_energy_overview_text_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_energy_overview_text_3 = obj;
            lv_obj_set_pos(obj, 752, 267);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "You can look at how many\nSessions are still possible, how\nmuch time you have left for your\nown session and how long the\nbattery still holds.");
        }
        {
            // tutorial_energy_overview_text_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_energy_overview_text_4 = obj;
            lv_obj_set_pos(obj, 752, 402);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "If you clicked a pop-up away you\ncan review them on the history\ncard.");
        }
        {
            // tutorial_energy_overview_gif
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_energy_overview_gif = obj;
            lv_obj_set_pos(obj, 46, 133);
            lv_obj_set_size(obj, 661, 386);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        }
        {
            // tutorial_energy_overview_next
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.tutorial_energy_overview_next = obj;
            lv_obj_set_pos(obj, 752, 494);
            lv_obj_set_size(obj, 242, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_tutorial_energy_overview_tutorial_energy_overview_next, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // tutorial_energy_overview_next_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.tutorial_energy_overview_next_icon = obj;
                    lv_obj_set_pos(obj, 151, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // tutorial_energy_overview_next_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.tutorial_energy_overview_next_label = obj;
                    lv_obj_set_pos(obj, 106, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Next");
                }
            }
        }
    }
    
    tick_screen_tutorial_energy_overview();
}

void delete_screen_tutorial_energy_overview() {
    lv_obj_delete(objects.tutorial_energy_overview);
    objects.tutorial_energy_overview = 0;
    objects.tutorial_energy_overview_card = 0;
    objects.tutorial_energy_overview_frame = 0;
    objects.tutorial_energy_overview_title = 0;
    objects.tutorial_energy_overview_text_1 = 0;
    objects.tutorial_energy_overview_text_2 = 0;
    objects.tutorial_energy_overview_text_3 = 0;
    objects.tutorial_energy_overview_text_4 = 0;
    objects.tutorial_energy_overview_gif = 0;
    objects.tutorial_energy_overview_next = 0;
    objects.tutorial_energy_overview_next_icon = 0;
    objects.tutorial_energy_overview_next_label = 0;
    deletePageFlowState(12);
}

void tick_screen_tutorial_energy_overview() {
    void *flowState = getFlowState(0, 12);
    (void)flowState;
}

void create_screen_tutorial_shop() {
    void *flowState = getFlowState(0, 13);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.tutorial_shop = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tutorial_shop_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_shop_card = obj;
            lv_obj_set_pos(obj, 34, 121);
            lv_obj_set_size(obj, 684, 410);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfefefc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_shop_frame
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_shop_frame = obj;
            lv_obj_set_pos(obj, 45, 132);
            lv_obj_set_size(obj, 663, 388);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_shop_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_shop_title = obj;
            lv_obj_set_pos(obj, 56, 77);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d3225), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Tutorial - Shop");
        }
        {
            // tutorial_shop_text_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_shop_text_1 = obj;
            lv_obj_set_pos(obj, 752, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "To customize your Profile you\ncan click on the top right corner.\nThis will send you to the profile\nsettings. You can see there on\nthe top right a button called\n“Shop”.");
        }
        {
            // tutorial_shop_text_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_shop_text_2 = obj;
            lv_obj_set_pos(obj, 752, 290);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "It will open an overview of all the\nitems you already have bought.\nIf you want a new one, just click\non it and buy it.");
        }
        {
            // tutorial_shop_text_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_shop_text_3 = obj;
            lv_obj_set_pos(obj, 752, 402);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "As long as you have enough\npoints you can wear anything\nyou want.");
        }
        {
            // tutorial_shop_gif
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_shop_gif = obj;
            lv_obj_set_pos(obj, 46, 133);
            lv_obj_set_size(obj, 661, 386);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        }
        {
            // tutorial_shop_next
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.tutorial_shop_next = obj;
            lv_obj_set_pos(obj, 752, 494);
            lv_obj_set_size(obj, 242, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_tutorial_shop_tutorial_shop_next, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // tutorial_shop_next_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.tutorial_shop_next_icon = obj;
                    lv_obj_set_pos(obj, 151, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // tutorial_shop_next_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.tutorial_shop_next_label = obj;
                    lv_obj_set_pos(obj, 106, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Next");
                }
            }
        }
    }
    
    tick_screen_tutorial_shop();
}

void delete_screen_tutorial_shop() {
    lv_obj_delete(objects.tutorial_shop);
    objects.tutorial_shop = 0;
    objects.tutorial_shop_card = 0;
    objects.tutorial_shop_frame = 0;
    objects.tutorial_shop_title = 0;
    objects.tutorial_shop_text_1 = 0;
    objects.tutorial_shop_text_2 = 0;
    objects.tutorial_shop_text_3 = 0;
    objects.tutorial_shop_gif = 0;
    objects.tutorial_shop_next = 0;
    objects.tutorial_shop_next_icon = 0;
    objects.tutorial_shop_next_label = 0;
    deletePageFlowState(13);
}

void tick_screen_tutorial_shop() {
    void *flowState = getFlowState(0, 13);
    (void)flowState;
}

void create_screen_tutorial_level() {
    void *flowState = getFlowState(0, 14);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.tutorial_level = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tutorial_level_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_level_card = obj;
            lv_obj_set_pos(obj, 34, 121);
            lv_obj_set_size(obj, 684, 410);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfefefc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_level_frame
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_level_frame = obj;
            lv_obj_set_pos(obj, 45, 132);
            lv_obj_set_size(obj, 663, 388);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xcac9c4), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // tutorial_level_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_level_title = obj;
            lv_obj_set_pos(obj, 56, 77);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1d3226), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_22, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Tutorial - Level");
        }
        {
            // tutorial_level_text_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_level_text_1 = obj;
            lv_obj_set_pos(obj, 752, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Use the last row of the physical\ndevice to finish the level. Put in\nall the tiles you see on the\nscreen.");
        }
        {
            // tutorial_level_text_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_level_text_2 = obj;
            lv_obj_set_pos(obj, 752, 244);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Replace the “?” Tile with your\nown answer.");
        }
        {
            // tutorial_level_text_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_level_text_3 = obj;
            lv_obj_set_pos(obj, 752, 312);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Don’t be afraid of putting the\nwrong tile in the placeholder. It\nwill show you by turning red and\nyou can change it as often as\nyou like.");
        }
        {
            // tutorial_level_text_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.tutorial_level_text_4 = obj;
            lv_obj_set_pos(obj, 752, 447);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x010000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_line_space(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Click on “Next” to continue the\nlevel.");
        }
        {
            // tutorial_level_gif
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tutorial_level_gif = obj;
            lv_obj_set_pos(obj, 46, 133);
            lv_obj_set_size(obj, 661, 386);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        }
        {
            // tutorial_level_next
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.tutorial_level_next = obj;
            lv_obj_set_pos(obj, 752, 494);
            lv_obj_set_size(obj, 242, 37);
            lv_obj_add_event_cb(obj, event_handler_cb_tutorial_level_tutorial_level_next, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x24533a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // tutorial_level_next_icon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.tutorial_level_next_icon = obj;
                    lv_obj_set_pos(obj, 151, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // tutorial_level_next_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.tutorial_level_next_label = obj;
                    lv_obj_set_pos(obj, 106, 11);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf3f9ef), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Next");
                }
            }
        }
    }
    
    tick_screen_tutorial_level();
}

void delete_screen_tutorial_level() {
    lv_obj_delete(objects.tutorial_level);
    objects.tutorial_level = 0;
    objects.tutorial_level_card = 0;
    objects.tutorial_level_frame = 0;
    objects.tutorial_level_title = 0;
    objects.tutorial_level_text_1 = 0;
    objects.tutorial_level_text_2 = 0;
    objects.tutorial_level_text_3 = 0;
    objects.tutorial_level_text_4 = 0;
    objects.tutorial_level_gif = 0;
    objects.tutorial_level_next = 0;
    objects.tutorial_level_next_icon = 0;
    objects.tutorial_level_next_label = 0;
    deletePageFlowState(14);
}

void tick_screen_tutorial_level() {
    void *flowState = getFlowState(0, 14);
    (void)flowState;
}

void create_screen_avatar_shop_page() {
    void *flowState = getFlowState(0, 15);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.avatar_shop_page = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7f0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // avatar-shop-background
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.avatar_shop_background = obj;
            lv_obj_set_pos(obj, 119, 139);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // avatar_shop_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_title = obj;
            lv_obj_set_pos(obj, 58, 94);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1c2d22), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_25, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Shop for your avatar");
        }
        {
            // avatar_shop_subtitle
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_subtitle = obj;
            lv_obj_set_pos(obj, 58, 125);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x919189), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Browse looks and unlock new styles with your coins.");
        }
        {
            // avatar_shop_avatar_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_avatar_title = obj;
            lv_obj_set_pos(obj, 180, 170);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1f2c1e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Your avatar");
        }
        {
            // avatar_shop_price_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_1 = obj;
            lv_obj_set_pos(obj, 466, 256);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3a2900), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_2 = obj;
            lv_obj_set_pos(obj, 602, 257);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3e2c00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_3 = obj;
            lv_obj_set_pos(obj, 738, 256);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3e2a00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_4 = obj;
            lv_obj_set_pos(obj, 874, 256);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3e2e00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_5 = obj;
            lv_obj_set_pos(obj, 466, 398);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3b2d00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_6 = obj;
            lv_obj_set_pos(obj, 602, 398);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x382b00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_7 = obj;
            lv_obj_set_pos(obj, 738, 398);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x392d00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_8
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_8 = obj;
            lv_obj_set_pos(obj, 874, 398);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3b2b00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_9
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_9 = obj;
            lv_obj_set_pos(obj, 466, 539);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3e2d00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_10
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_10 = obj;
            lv_obj_set_pos(obj, 602, 539);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3c3000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_11
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_11 = obj;
            lv_obj_set_pos(obj, 738, 539);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3b2c00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // avatar_shop_price_12
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.avatar_shop_price_12 = obj;
            lv_obj_set_pos(obj, 874, 539);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3c2b00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_semi_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "20");
        }
        {
            // NavBarAvatarShop
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_avatar_shop = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 17), 265);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 374, 154);
            lv_obj_set_size(obj, 558, 437);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // avatar_shop_item_1
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_1 = obj;
                    lv_obj_set_pos(obj, -5, -3);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 19), 294);
                }
                {
                    // avatar_shop_item_2
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_2 = obj;
                    lv_obj_set_pos(obj, 131, -3);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 20), 298);
                }
                {
                    // avatar_shop_item_3
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_3 = obj;
                    lv_obj_set_pos(obj, 267, -3);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 21), 302);
                }
                {
                    // avatar_shop_item_4
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_4 = obj;
                    lv_obj_set_pos(obj, 403, -3);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 22), 306);
                }
                {
                    // avatar_shop_item_5
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_5 = obj;
                    lv_obj_set_pos(obj, -5, 138);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 23), 310);
                }
                {
                    // avatar_shop_item_6
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_6 = obj;
                    lv_obj_set_pos(obj, 131, 138);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 24), 314);
                }
                {
                    // avatar_shop_item_7
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_7 = obj;
                    lv_obj_set_pos(obj, 267, 138);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 25), 318);
                }
                {
                    // avatar_shop_item_8
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_8 = obj;
                    lv_obj_set_pos(obj, 403, 138);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 26), 322);
                }
                {
                    // avatar_shop_item_9
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_9 = obj;
                    lv_obj_set_pos(obj, -5, 279);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 27), 326);
                }
                {
                    // avatar_shop_item_10
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_10 = obj;
                    lv_obj_set_pos(obj, 131, 279);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 28), 330);
                }
                {
                    // avatar_shop_item_11
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_11 = obj;
                    lv_obj_set_pos(obj, 267, 279);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 29), 334);
                }
                {
                    // avatar_shop_item_12
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    objects.avatar_shop_item_12 = obj;
                    lv_obj_set_pos(obj, 403, 279);
                    lv_obj_set_size(obj, 140, 140);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    create_user_widget_shop_item(obj, getFlowState(flowState, 30), 338);
                }
            }
        }
        {
            // avatar_shop_figure
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.avatar_shop_figure = obj;
            lv_obj_set_pos(obj, 137, 240);
            lv_obj_set_size(obj, 200, 300);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // avatar_shop_overlay
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.avatar_shop_overlay = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 600);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // avatar-overlay-buy-wear
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.avatar_overlay_buy_wear = obj;
                    lv_obj_set_pos(obj, 230, 18);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // buy_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.buy_title = obj;
                    lv_obj_set_pos(obj, 355, 66);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3126), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Buy & wear");
                }
                {
                    // buy_subtitle
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.buy_subtitle = obj;
                    lv_obj_set_pos(obj, 355, 99);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x898a84), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_medium_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Choose an action for the selected item");
                }
                {
                    // buy_balance
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.buy_balance = obj;
                    lv_obj_set_pos(obj, 295, 431);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x83837b), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_medium_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Your balance");
                }
                {
                    // buy_price_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.buy_price_title = obj;
                    lv_obj_set_pos(obj, 666, 436);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x86877f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_medium_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Item price");
                }
                {
                    // buy_coins
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.buy_coins = obj;
                    lv_obj_set_pos(obj, 671, 459);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3124), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "coins");
                }
                {
                    // avatar_overlay_item
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.avatar_overlay_item = obj;
                    lv_obj_set_pos(obj, 458, 175);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // avatar_overlay_action
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.avatar_overlay_action = obj;
                    lv_obj_set_pos(obj, 294, 338);
                    lv_obj_set_size(obj, 436, 72);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xd6e3c9), LV_PART_MAIN | LV_STATE_PRESSED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // avatar_overlay_action_icon
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.avatar_overlay_action_icon = obj;
                            lv_obj_set_pos(obj, 12, 12);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // avatar_overlay_action_title
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.avatar_overlay_action_title = obj;
                            lv_obj_set_pos(obj, 72, 12);
                            lv_obj_set_size(obj, 340, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                        {
                            // avatar_overlay_action_detail
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.avatar_overlay_action_detail = obj;
                            lv_obj_set_pos(obj, 72, 40);
                            lv_obj_set_size(obj, 340, LV_SIZE_CONTENT);
                            lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x68736c), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                    }
                }
                {
                    // avatar_close_button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.avatar_close_button = obj;
                    lv_obj_set_pos(obj, 690, 64);
                    lv_obj_set_size(obj, 48, 48);
                    lv_obj_add_event_cb(obj, event_handler_cb_avatar_shop_page_avatar_close_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // avatar_overlay_balance
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.avatar_overlay_balance = obj;
                    lv_obj_set_pos(obj, 334, 458);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // avatar_overlay_price
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.avatar_overlay_price = obj;
                    lv_obj_set_pos(obj, 634, 456);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_avatar_shop_page();
}

void delete_screen_avatar_shop_page() {
    lv_obj_delete(objects.avatar_shop_page);
    objects.avatar_shop_page = 0;
    objects.avatar_shop_background = 0;
    objects.avatar_shop_title = 0;
    objects.avatar_shop_subtitle = 0;
    objects.avatar_shop_avatar_title = 0;
    objects.avatar_shop_price_1 = 0;
    objects.avatar_shop_price_2 = 0;
    objects.avatar_shop_price_3 = 0;
    objects.avatar_shop_price_4 = 0;
    objects.avatar_shop_price_5 = 0;
    objects.avatar_shop_price_6 = 0;
    objects.avatar_shop_price_7 = 0;
    objects.avatar_shop_price_8 = 0;
    objects.avatar_shop_price_9 = 0;
    objects.avatar_shop_price_10 = 0;
    objects.avatar_shop_price_11 = 0;
    objects.avatar_shop_price_12 = 0;
    objects.nav_bar_avatar_shop = 0;
    objects.avatar_shop_item_1 = 0;
    objects.avatar_shop_item_2 = 0;
    objects.avatar_shop_item_3 = 0;
    objects.avatar_shop_item_4 = 0;
    objects.avatar_shop_item_5 = 0;
    objects.avatar_shop_item_6 = 0;
    objects.avatar_shop_item_7 = 0;
    objects.avatar_shop_item_8 = 0;
    objects.avatar_shop_item_9 = 0;
    objects.avatar_shop_item_10 = 0;
    objects.avatar_shop_item_11 = 0;
    objects.avatar_shop_item_12 = 0;
    objects.avatar_shop_figure = 0;
    objects.avatar_shop_overlay = 0;
    objects.avatar_overlay_buy_wear = 0;
    objects.buy_title = 0;
    objects.buy_subtitle = 0;
    objects.buy_balance = 0;
    objects.buy_price_title = 0;
    objects.buy_coins = 0;
    objects.avatar_overlay_item = 0;
    objects.avatar_overlay_action = 0;
    objects.avatar_overlay_action_icon = 0;
    objects.avatar_overlay_action_title = 0;
    objects.avatar_overlay_action_detail = 0;
    objects.avatar_close_button = 0;
    objects.avatar_overlay_balance = 0;
    objects.avatar_overlay_price = 0;
    deletePageFlowState(15);
}

void tick_screen_avatar_shop_page() {
    void *flowState = getFlowState(0, 15);
    (void)flowState;
    tick_user_widget_nav_bar(getFlowState(flowState, 17), 265);
    tick_user_widget_shop_item(getFlowState(flowState, 19), 294);
    tick_user_widget_shop_item(getFlowState(flowState, 20), 298);
    tick_user_widget_shop_item(getFlowState(flowState, 21), 302);
    tick_user_widget_shop_item(getFlowState(flowState, 22), 306);
    tick_user_widget_shop_item(getFlowState(flowState, 23), 310);
    tick_user_widget_shop_item(getFlowState(flowState, 24), 314);
    tick_user_widget_shop_item(getFlowState(flowState, 25), 318);
    tick_user_widget_shop_item(getFlowState(flowState, 26), 322);
    tick_user_widget_shop_item(getFlowState(flowState, 27), 326);
    tick_user_widget_shop_item(getFlowState(flowState, 28), 330);
    tick_user_widget_shop_item(getFlowState(flowState, 29), 334);
    tick_user_widget_shop_item(getFlowState(flowState, 30), 338);
    {
        bool new_val = evalBooleanProperty(flowState, 32, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.avatar_shop_overlay, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.avatar_shop_overlay;
            if (new_val) {
                lv_obj_add_flag(objects.avatar_shop_overlay, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.avatar_shop_overlay, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 45, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.avatar_overlay_balance);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.avatar_overlay_balance;
            lv_label_set_text(objects.avatar_overlay_balance, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 46, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.avatar_overlay_price);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.avatar_overlay_price;
            lv_label_set_text(objects.avatar_overlay_price, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_clear_sensors() {
    void *flowState = getFlowState(0, 16);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.clear_sensors = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1024, 600);
    {
        lv_obj_t *parent_obj = obj;
        {
            // clear_sensors_card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensors_card = obj;
            lv_obj_set_pos(obj, 62, 116);
            lv_obj_set_size(obj, 900, 430);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xf0ebdd), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // clear_sensors_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.clear_sensors_title = obj;
            lv_obj_set_pos(obj, 62, 150);
            lv_obj_set_size(obj, 900, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Take all tiles off the sensors");
        }
        {
            // clear_sensor_1_free
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_1_free = obj;
            lv_obj_set_pos(obj, 152, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // clear_sensor_1_free_text
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.clear_sensor_1_free_text = obj;
                    lv_obj_set_pos(obj, 0, 78);
                    lv_obj_set_size(obj, 188, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Free");
                }
            }
        }
        {
            // clear_sensor_1_taken
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_1_taken = obj;
            lv_obj_set_pos(obj, 152, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xb0202a), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // clear_sensor_1_tile
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.clear_sensor_1_tile = obj;
            lv_obj_set_pos(obj, 169, 249);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // clear_sensor_1_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.clear_sensor_1_name = obj;
            lv_obj_set_pos(obj, 152, 444);
            lv_obj_set_size(obj, 200, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x5e6f66), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Sensor 1");
        }
        {
            // clear_sensor_2_free
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_2_free = obj;
            lv_obj_set_pos(obj, 412, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // clear_sensor_2_free_text
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.clear_sensor_2_free_text = obj;
                    lv_obj_set_pos(obj, 0, 78);
                    lv_obj_set_size(obj, 188, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Free");
                }
            }
        }
        {
            // clear_sensor_2_taken
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_2_taken = obj;
            lv_obj_set_pos(obj, 412, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xb0202a), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // clear_sensor_2_tile
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.clear_sensor_2_tile = obj;
            lv_obj_set_pos(obj, 429, 249);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // clear_sensor_2_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.clear_sensor_2_name = obj;
            lv_obj_set_pos(obj, 412, 444);
            lv_obj_set_size(obj, 200, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x5e6f66), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Sensor 2");
        }
        {
            // clear_sensor_3_free
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_3_free = obj;
            lv_obj_set_pos(obj, 672, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // clear_sensor_3_free_text
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.clear_sensor_3_free_text = obj;
                    lv_obj_set_pos(obj, 0, 78);
                    lv_obj_set_size(obj, 188, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_38, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Free");
                }
            }
        }
        {
            // clear_sensor_3_taken
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.clear_sensor_3_taken = obj;
            lv_obj_set_pos(obj, 672, 232);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xb0202a), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // clear_sensor_3_tile
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.clear_sensor_3_tile = obj;
            lv_obj_set_pos(obj, 689, 249);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        }
        {
            // clear_sensor_3_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.clear_sensor_3_name = obj;
            lv_obj_set_pos(obj, 672, 444);
            lv_obj_set_size(obj, 200, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x5e6f66), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Sensor 3");
        }
        {
            // clear_sensors_status
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.clear_sensors_status = obj;
            lv_obj_set_pos(obj, 62, 494);
            lv_obj_set_size(obj, 900, LV_SIZE_CONTENT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // NavBarClearSensors
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.nav_bar_clear_sensors = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_nav_bar(obj, getFlowState(flowState, 19), 342);
        }
    }
    
    tick_screen_clear_sensors();
}

void delete_screen_clear_sensors() {
    lv_obj_delete(objects.clear_sensors);
    objects.clear_sensors = 0;
    objects.clear_sensors_card = 0;
    objects.clear_sensors_title = 0;
    objects.clear_sensor_1_free = 0;
    objects.clear_sensor_1_free_text = 0;
    objects.clear_sensor_1_taken = 0;
    objects.clear_sensor_1_tile = 0;
    objects.clear_sensor_1_name = 0;
    objects.clear_sensor_2_free = 0;
    objects.clear_sensor_2_free_text = 0;
    objects.clear_sensor_2_taken = 0;
    objects.clear_sensor_2_tile = 0;
    objects.clear_sensor_2_name = 0;
    objects.clear_sensor_3_free = 0;
    objects.clear_sensor_3_free_text = 0;
    objects.clear_sensor_3_taken = 0;
    objects.clear_sensor_3_tile = 0;
    objects.clear_sensor_3_name = 0;
    objects.clear_sensors_status = 0;
    objects.nav_bar_clear_sensors = 0;
    deletePageFlowState(16);
}

void tick_screen_clear_sensors() {
    void *flowState = getFlowState(0, 16);
    (void)flowState;
    {
        bool new_val = evalBooleanProperty(flowState, 3, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_1_free, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_1_free;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_1_free, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_1_free, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 5, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_1_taken, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_1_taken;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_1_taken, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_1_taken, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 6, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_1_tile, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_1_tile;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_1_tile, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_1_tile, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 8, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_2_free, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_2_free;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_2_free, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_2_free, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 10, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_2_taken, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_2_taken;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_2_taken, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_2_taken, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 11, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_2_tile, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_2_tile;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_2_tile, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_2_tile, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 13, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_3_free, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_3_free;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_3_free, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_3_free, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 15, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_3_taken, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_3_taken;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_3_taken, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_3_taken, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 16, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.clear_sensor_3_tile, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.clear_sensor_3_tile;
            if (new_val) {
                lv_obj_add_flag(objects.clear_sensor_3_tile, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(objects.clear_sensor_3_tile, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 18, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.clear_sensors_status);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.clear_sensors_status;
            lv_label_set_text(objects.clear_sensors_status, new_val);
            tick_value_change_obj = NULL;
        }
    }
    tick_user_widget_nav_bar(getFlowState(flowState, 19), 342);
}

void create_user_widget_nav_bar(lv_obj_t *parent_obj, void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1024, 66);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7f0), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xc8cabf), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, 0, 20);
                    lv_obj_set_size(obj, 960, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x1b3427), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // back-pill
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                    lv_obj_set_pos(obj, 48, 13);
                    lv_obj_set_size(obj, 75, 40);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // back-icon
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 3] = obj;
                            lv_obj_set_pos(obj, 8, 13);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // back-label
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 4] = obj;
                            lv_obj_set_pos(obj, 28, 13);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x213126), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Back");
                        }
                    }
                }
                {
                    // user-selection-pill
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 5] = obj;
                    lv_obj_set_pos(obj, 47, 10);
                    lv_obj_set_size(obj, 157, 47);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfaf7ee), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0x406249), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_FULL, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // user-selection-icon
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 6] = obj;
                            lv_obj_set_pos(obj, 18, 11);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // user-selection-label
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 7] = obj;
                            lv_obj_set_pos(obj, 47, 14);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x263027), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "User selection");
                        }
                    }
                }
                {
                    // battery-image
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 8] = obj;
                    lv_obj_set_pos(obj, 669, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // help-pill
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 9] = obj;
                    lv_obj_set_pos(obj, 762, 13);
                    lv_obj_set_size(obj, 104, 40);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // help-icon
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 10] = obj;
                            lv_obj_set_pos(obj, 17, 7);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // help-label
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 11] = obj;
                            lv_obj_set_pos(obj, 58, 13);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x243427), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Help");
                        }
                    }
                }
                {
                    // coins-image
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 12] = obj;
                    lv_obj_set_pos(obj, 936, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // battery-image-no-coins
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 13] = obj;
                    lv_obj_set_pos(obj, 726, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                }
                {
                    // help-pill-no-coins
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 14] = obj;
                    lv_obj_set_pos(obj, 825, 13);
                    lv_obj_set_size(obj, 104, 40);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // help-icon-no-coins
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 15] = obj;
                            lv_obj_set_pos(obj, 17, 7);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                        {
                            // help-label-no-coins
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 16] = obj;
                            lv_obj_set_pos(obj, 58, 13);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x243427), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_quicksand_bold_13, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Help");
                        }
                    }
                }
                {
                    // back-button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 17] = obj;
                    lv_obj_set_pos(obj, 48, 13);
                    lv_obj_set_size(obj, 75, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_back_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // battery-button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 18] = obj;
                    lv_obj_set_pos(obj, 670, 13);
                    lv_obj_set_size(obj, 80, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_battery_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // help-button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 19] = obj;
                    lv_obj_set_pos(obj, 762, 13);
                    lv_obj_set_size(obj, 105, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_help_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // avatar-button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 20] = obj;
                    lv_obj_set_pos(obj, 879, 9);
                    lv_obj_set_size(obj, 48, 48);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_avatar_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x9e9e9e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // avatar-image
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 21] = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // coins-button
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 22] = obj;
                    lv_obj_set_pos(obj, 939, 13);
                    lv_obj_set_size(obj, 55, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_coins_button, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x9e9e9e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 23] = obj;
                            lv_obj_set_pos(obj, 29, 12);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x18352a), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                    }
                }
                {
                    // battery-button-no-coins
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 24] = obj;
                    lv_obj_set_pos(obj, 727, 13);
                    lv_obj_set_size(obj, 80, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_battery_button_no_coins, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // help-button-no-coins
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 25] = obj;
                    lv_obj_set_pos(obj, 825, 13);
                    lv_obj_set_size(obj, 105, 40);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_help_button_no_coins, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xe8efdf), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // avatar-button-no-coins
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 26] = obj;
                    lv_obj_set_pos(obj, 948, 9);
                    lv_obj_set_size(obj, 48, 48);
                    lv_obj_add_event_cb(obj, event_handler_cb_nav_bar_avatar_button_no_coins, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x9e9e9e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // avatar-image-no-coins
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 27] = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
            }
        }
    }
}

void tick_user_widget_nav_bar(void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    {
        const char *new_val = evalTextProperty(flowState, 0, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 1]);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 1];
            lv_label_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 1], new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 2, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 2], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 2];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 2], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 2], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 5, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 5];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 8, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 8], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 8];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 8], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 8], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 9, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 9], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 9];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 9], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 9], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 12, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 12], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 12];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 12], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 12], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 13, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 13], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 13];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 13], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 13], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 14, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 14], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 14];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 14], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 14], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 18, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 18], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 18];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 18], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 18], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 19, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 19], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 19];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 19], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 19], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 20, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 20], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 20];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 20], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 20], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 22, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 22], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 22];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 22], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 22], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 23, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 23]);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 23];
            lv_label_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 23], new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 24, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 24], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 24];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 24], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 24], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 25, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 25], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 25];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 25], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 25], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 26, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 26], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 26];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 26], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 26], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
}

void create_user_widget_level_point(lv_obj_t *parent_obj, void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 100, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_level_point_obj2, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // level
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, 2, 2);
                    lv_obj_set_size(obj, 96, 96);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_add_event_cb(obj, event_handler_cb_level_point_level, LV_EVENT_ALL, flowState);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // level-image
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                            lv_obj_set_pos(obj, 8, 46);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // level_done
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 3] = obj;
                    lv_obj_set_pos(obj, 2, 2);
                    lv_obj_set_size(obj, 96, 96);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_add_event_cb(obj, event_handler_cb_level_point_level_done, LV_EVENT_ALL, flowState);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // level-done-image
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 4] = obj;
                            lv_obj_set_pos(obj, 8, 4);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
                {
                    // level_ongoing
                    lv_obj_t *obj = lv_obj_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 5] = obj;
                    lv_obj_set_pos(obj, 2, 2);
                    lv_obj_set_size(obj, 96, 96);
                    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_add_event_cb(obj, event_handler_cb_level_point_level_ongoing, LV_EVENT_ALL, flowState);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // level-ongoing-image
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 6] = obj;
                            lv_obj_set_pos(obj, 8, 4);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                        }
                    }
                }
            }
        }
    }
}

void tick_user_widget_level_point(void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    {
        bool new_val = evalBooleanProperty(flowState, 1, 3, "Failed to evaluate Clickable flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 0];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_CLICKABLE);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_CLICKABLE);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 3, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 3], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 3];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 3], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 3], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 5, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 5];
            if (new_val) {
                lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
}

void create_user_widget_complete_level_button(lv_obj_t *parent_obj, void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            // lvl1_complete_level_button
            lv_obj_t *obj = lv_button_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 0, 25);
            lv_obj_set_size(obj, 150, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_complete_level_button_lvl1_complete_level_button, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
}

void tick_user_widget_complete_level_button(void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    {
        const char *new_val = evalTextProperty(flowState, 0, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 1]);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 1];
            lv_label_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 1], new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_user_widget_shop_item(lv_obj_t *parent_obj, void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            // card
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 8, 7);
            lv_obj_set_size(obj, 124, 126);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_shop_item_card, LV_EVENT_ALL, flowState);
            lv_obj_set_style_radius(obj, 16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_opa(obj, 50, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // owned_badge
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
            lv_obj_set_pos(obj, 53, 96);
            lv_obj_set_size(obj, 72, 33);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2f6b45), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // owned_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                    lv_obj_set_pos(obj, 0, 8);
                    lv_obj_set_size(obj, 72, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_DOT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfffdf7), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
}

void tick_user_widget_shop_item(void *flowState, int startWidgetIndex) {
    (void)flowState;
    (void)startWidgetIndex;
}

typedef void (*create_screen_func_t)();
create_screen_func_t create_screen_funcs[] = {
    create_screen_home_page,
    create_screen_user_list_view,
    create_screen_user_creation,
    create_screen_chapters,
    create_screen_roadmap,
    create_screen_level1,
    create_screen_level2,
    create_screen_testing_sensors,
    create_screen_profile_page,
    create_screen_shop_page,
    create_screen_ai_forecast,
    create_screen_tutorial_add_user,
    create_screen_tutorial_energy_overview,
    create_screen_tutorial_shop,
    create_screen_tutorial_level,
    create_screen_avatar_shop_page,
    create_screen_clear_sensors,
};
void create_screen(int screen_index) {
    create_screen_funcs[screen_index]();
}
void create_screen_by_id(enum ScreensEnum screenId) {
    create_screen_funcs[screenId - 1]();
}

typedef void (*delete_screen_func_t)();
delete_screen_func_t delete_screen_funcs[] = {
    delete_screen_home_page,
    delete_screen_user_list_view,
    delete_screen_user_creation,
    delete_screen_chapters,
    delete_screen_roadmap,
    delete_screen_level1,
    delete_screen_level2,
    delete_screen_testing_sensors,
    delete_screen_profile_page,
    delete_screen_shop_page,
    delete_screen_ai_forecast,
    delete_screen_tutorial_add_user,
    delete_screen_tutorial_energy_overview,
    delete_screen_tutorial_shop,
    delete_screen_tutorial_level,
    delete_screen_avatar_shop_page,
    delete_screen_clear_sensors,
};
void delete_screen(int screen_index) {
    delete_screen_funcs[screen_index]();
}
void delete_screen_by_id(enum ScreensEnum screenId) {
    delete_screen_funcs[screenId - 1]();
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_home_page,
    tick_screen_user_list_view,
    tick_screen_user_creation,
    tick_screen_chapters,
    tick_screen_roadmap,
    tick_screen_level1,
    tick_screen_level2,
    tick_screen_testing_sensors,
    tick_screen_profile_page,
    tick_screen_shop_page,
    tick_screen_ai_forecast,
    tick_screen_tutorial_add_user,
    tick_screen_tutorial_energy_overview,
    tick_screen_tutorial_shop,
    tick_screen_tutorial_level,
    tick_screen_avatar_shop_page,
    tick_screen_clear_sensors,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 17) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "Quicksand_Bold_38", &ui_font_quicksand_bold_38 },
    { "Quicksand_Bold_24", &ui_font_quicksand_bold_24 },
    { "Quicksand_SemiBold_13", &ui_font_quicksand_semi_bold_13 },
    { "Quicksand_SemiBold_14", &ui_font_quicksand_semi_bold_14 },
    { "Quicksand_Medium_13", &ui_font_quicksand_medium_13 },
    { "Quicksand_SemiBold_10", &ui_font_quicksand_semi_bold_10 },
    { "Quicksand_SemiBold_12", &ui_font_quicksand_semi_bold_12 },
    { "Quicksand_Bold_8", &ui_font_quicksand_bold_8 },
    { "Quicksand_Bold_9", &ui_font_quicksand_bold_9 },
    { "Quicksand_Bold_13", &ui_font_quicksand_bold_13 },
    { "Quicksand_Bold_14", &ui_font_quicksand_bold_14 },
    { "Quicksand_Bold_15", &ui_font_quicksand_bold_15 },
    { "Quicksand_Bold_18", &ui_font_quicksand_bold_18 },
    { "Quicksand_Bold_20", &ui_font_quicksand_bold_20 },
    { "Quicksand_Bold_22", &ui_font_quicksand_bold_22 },
    { "Quicksand_Bold_25", &ui_font_quicksand_bold_25 },
    { "Quicksand_Bold_28", &ui_font_quicksand_bold_28 },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
//
//

void create_screens() {
    
    eez_flow_init_fonts(fonts, sizeof(fonts) / sizeof(ext_font_desc_t));

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    
    eez_flow_set_create_screen_func(create_screen);
    eez_flow_set_delete_screen_func(delete_screen);
    
    // Create screens
    create_screen_home_page();
    create_screen_user_list_view();
    create_screen_user_creation();
    create_screen_chapters();
    create_screen_roadmap();
    create_screen_level1();
    create_screen_level2();
    create_screen_testing_sensors();
    create_screen_profile_page();
    create_screen_shop_page();
    create_screen_ai_forecast();
    create_screen_tutorial_add_user();
    create_screen_tutorial_energy_overview();
    create_screen_tutorial_shop();
    create_screen_tutorial_level();
    create_screen_avatar_shop_page();
    create_screen_clear_sensors();
}