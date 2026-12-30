//
// Created by zachb on 12/24/2026.
//

#include "uiInternal.hpp"


namespace {

    const char* btnm_map[] = {
        "1", "2", "3", "\n",
        "4", "5", "6", "\n",
        "7", "8", "9", "\n",
        ".", "0", LV_SYMBOL_BACKSPACE, "\n",
        "-", "+", LV_SYMBOL_OK, ""
    };

    void onTextAreaEvent(lv_event_t* e) {
        auto* keyboard = static_cast<lv_obj_t*>(lv_event_get_user_data(e));
        auto* textArea = lv_event_get_target_obj(e);

        lv_event_code_t code = lv_event_get_code(e);

        switch (code) {
            case LV_EVENT_FOCUSED:
            case LV_EVENT_CLICKED:
                lv_keyboard_set_textarea(keyboard, textArea);
                lv_obj_set_hidden(keyboard, false);
                break;
            case LV_EVENT_DEFOCUSED:
                lv_keyboard_set_textarea(keyboard, nullptr);
                lv_obj_set_hidden(keyboard, true);
                break;
            default:
                break;
        }
    }

    void onKeyboardEvent(lv_event_t* e) {
        auto* keyboard = static_cast<lv_obj_t*>(lv_event_get_user_data(e));
        lv_obj_set_hidden(keyboard, true);
    }

}

namespace ui {
    void keyboard(lv_obj_t* tab, lv_obj_t* text) {
        lv_obj_t* numBoard = lv_keyboard_create(tab);
        lv_obj_align(numBoard, LV_ALIGN_BOTTOM_MID, 230, 0);
        lv_obj_set_size(numBoard, 300, 370);
        lv_obj_set_hidden(numBoard, true);
        lv_buttonmatrix_set_map(numBoard, btnm_map);

        lv_obj_add_event_cb(text, onTextAreaEvent, LV_EVENT_ALL, numBoard);
        lv_obj_add_event_cb(numBoard, onKeyboardEvent, LV_EVENT_READY, numBoard);
        lv_obj_add_event_cb(numBoard, onKeyboardEvent, LV_EVENT_CANCEL, numBoard);

    }
}
