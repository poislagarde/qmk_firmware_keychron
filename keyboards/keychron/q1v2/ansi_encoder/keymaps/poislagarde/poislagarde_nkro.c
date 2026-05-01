/* Copyright 2026 Pablo Ois Lagarde
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "poislagarde_nkro.h"
#include "blinking_effect.h"

void set_nkro_helper(bool nkro) {
    keymap_config.nkro = nkro;
    clear_keyboard();  // clear to prevent stuck keys
}

void eeconfig_update_nkro(void) {
    // avoid persisting win lock state
    bool no_gui = keymap_config.no_gui;
    keymap_config.no_gui = false;

    eeconfig_update_keymap(&keymap_config);

    // restore win lock state
    keymap_config.no_gui = no_gui;

}

void set_nkro(bool enable) {
    if (keymap_config.nkro != enable) {
        set_nkro_helper(enable);
        eeconfig_update_nkro();
    }

    if (enable) {
        start_blinking_effect(RGB_GREEN);
    } else {
        start_blinking_effect(RGB_RED);
    }
}

void handle_nkro_keycode(uint16_t keycode) {
  switch (keycode) {
    case NK_TOGG:
        if (keymap_config.nkro) {
            // turn NKRO OFF
            set_nkro(false);
        } else {
            // turn NKRO ON
            set_nkro(true);
        }
        break;
    case NK_ON:
        // turn NKRO ON
        set_nkro(true);
        break;
    case NK_OFF:
        // turn NKRO OFF
        set_nkro(false);
        break;
  }
}
