#/*
 * mGui- mgui_interface.h
 * Copyright (c) 2026 mGui.dev
 * Licensed under the MIT License.
 * See LICENSE file for details.
 */

/**
 * @file    mgui_interface.h
 * @brief   Public API for the mGui widget library.
 *
 * This header exposes every function an application needs to:
 *   - create and destroy widget trees,
 *   - configure widget appearance and behaviour,
 *   - forward touch / keyboard input events,
 *   - drive the GUI task loop.
 *
 * All widget pointers are typed as mgui_widget_t*.  The internal layout is
 * opaque and must not be accessed directly.
 *
 * Minimum usage pattern:
 * @code
 *   mgui_init(SCREEN_WIDTH, SCREEN_HEIGHT, MGUI_BUFFER_SIZE_KB, 30); // width, height, buffer size, 30 Hz task rate
 *   mgui_task_per_cycle(5);
 *
 *   mgui_widget_t* screen = mgui_allocate_widget(NULL, MGUI_WIDGET_SCREEN,
 *       (mgui_area_t){0,0,SCREEN_WIDTH,SCREEN_HEIGHT}, MGUI_COLOR_BLACK);
 *
 *   // ... build widget tree ...
 *
 *   while (1) {
 *       mgui_input_device_mouse_down(touch_pos, touch_state);
 *       mgui_task_execute();
 *   }
 * @endcode
 */

#ifndef _MGUI_INTERFACE_H
#define _MGUI_INTERFACE_H
#include "../inc/mgui_common_defs.h"

/**
 * Returns the GUI library version string.
 * @return  Null-terminated string, e.g. "1.4.2". The pointer is to static storage — do not free it.
 */
const char* mgui_get_version_string();

/**
 * Allocates and initialises a new widget.
 * @param parent  Parent widget that owns this object, or NULL for a root screen.
 * @param type    Widget type (MGUI_WIDGET_BOX, MGUI_WIDGET_LABEL, …).
 * @param area    Position and size {x, y, width, height} relative to the parent.
 * @param color   Initial background fill colour.
 * @return        Pointer to the new widget, or NULL on allocation failure.
 */
mgui_widget_t* mgui_allocate_widget(mgui_widget_t* parent, mgui_widget_type_t type, mgui_area_t area, mgui_color_t color);

/**
 * Frees an entire screen widget tree and sets the caller's pointer to NULL.
 * @param screen  Address of the screen pointer to free. Safe to call with *screen == NULL.
 */
void mgui_widget_free_screen(mgui_widget_t** screen);

/**
 * Safely deletes a single widget, repaints the area it occupied, then sets the caller's pointer to NULL.
 * @param obj  Address of the widget pointer to delete. Safe to call with *obj == NULL.
 */
void mgui_widget_delete_safe(mgui_widget_t** obj);

/* ── Common widget properties ─────────────────────────────────────────────── */
/**
 * Sets the horizontal and vertical alignment offsets for a widget.
 * @param obj       Target widget.
 * @param x_offset  Horizontal offset in pixels from the aligned position.
 * @param y_offset  Vertical offset in pixels from the aligned position.
 */
void mgui_widget_set_align_offset(mgui_widget_t* obj, int16_t x_offset, int16_t y_offset);

/**
 * Sets the border colour and stroke width of a widget.
 * @param obj    Target widget.
 * @param color  Border colour.
 * @param width  Border thickness in pixels (0 = no border).
 */
void mgui_widget_border_property(mgui_widget_t* obj, mgui_color_t color, uint8_t width);

/**
 * Moves a widget to a new position relative to its parent.
 * @param obj  Target widget.
 * @param x    Horizontal offset in pixels from the parent's left edge.
 * @param y    Vertical offset in pixels from the parent's top edge.
 */
void mgui_widget_set_pos(mgui_widget_t* obj, int16_t x, int16_t y);

/**
 * Resizes a widget.
 * @param obj     Target widget.
 * @param width   New width in pixels.
 * @param height  New height in pixels.
 */
void mgui_widget_set_size(mgui_widget_t* obj, int16_t width, int16_t height);

/**
 * Changes the background fill colour of a widget.
 * @param obj    Target widget.
 * @param color  New background colour.
 */
void mgui_widget_color_change(mgui_widget_t* obj, mgui_color_t color);

/**
 * Sets the corner radius of a widget and chooses filled vs. outline drawing.
 * @param obj     Target widget.
 * @param radius  Corner radius in pixels (0 = sharp corners).
 * @param filled  true = solid fill, false = outline only.
 */
void mgui_widget_radius_property(mgui_widget_t* obj, int16_t radius, bool filled);

/**
 * Aligns a widget within its parent.
 * @param obj    Target widget.
 * @param align  Alignment flag, e.g. MGUI_ALIGN_CENTER, MGUI_ALIGN_TOP_LEFT, …
 */
void mgui_widget_align(mgui_widget_t* obj, mgui_align_t align);

/**
 * Sets the background colour of a label widget.
 * @param obj    Target label widget.
 * @param color  Background colour (used behind the rendered glyphs).
 */
void mgui_widget_label_set_bg_color(mgui_widget_t* obj, mgui_color_t color);

/**
 * Shows or hides a widget and all its children.
 * @param obj      Target widget.
 * @param visible  true = visible, false = hidden.
 */
void mgui_widget_set_visible(mgui_widget_t* obj, bool visible);

/**
 * Assigns an event callback and marks the widget as clickable.
 * Pass NULL to remove the callback and disable click handling.
 * @param obj       Target widget.
 * @param callback  Function called on MGUI_EVENT_CLICKED / MGUI_EVENT_PRESSED, or NULL.
 */
void mgui_widget_click_handler(mgui_widget_t* obj, mgui_event_callback_t callback);

/* ── Box ──────────────────────────────────────────────────────────────────── */

/**
 * Selects whether a box widget is drawn as a solid fill or an outline only.
 * @param obj     Target box widget.
 * @param filled  true = solid fill, false = outline only.
 */
void mgui_widget_box_set_filled(mgui_widget_t* obj, bool filled);

/**
 * Sets the corner radius of a box widget.
 * @param obj     Target box widget.
 * @param radius  Corner radius in pixels (0 = sharp corners).
 */
void mgui_widget_box_set_radius(mgui_widget_t* obj, uint8_t radius);

/* ── Button ───────────────────────────────────────────────────────────────── */

/**
 * Sets the corner radius of a button widget.
 * @param obj     Target button widget.
 * @param radius  Corner radius in pixels (0 = sharp corners).
 */
void mgui_widget_button_set_radius(mgui_widget_t* obj, uint8_t radius);

/**
 * Selects whether a button is drawn as a solid fill or an outline only.
 * @param obj     Target button widget.
 * @param filled  true = solid fill, false = outline only.
 */
void mgui_widget_button_set_filled(mgui_widget_t* obj, bool filled);

/**
 * Sets the label text displayed on a button.
 * @param obj   Target button widget.
 * @param text  Null-terminated string. The widget copies the text internally.
 */
void mgui_widget_button_text(mgui_widget_t* obj, const char* text);

/**
 * Sets the text colour of a button's label.
 * @param obj    Target button widget.
 * @param color  Foreground (text) colour.
 */
void mgui_widget_button_text_color(mgui_widget_t* obj, mgui_color_t color);

/**
 * Selects the built-in font used to render a button's label.
 * @param obj        Target button widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_button_font_type(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/* ── Label ────────────────────────────────────────────────────────────────── */

/**
 * Sets the display text of a label widget.
 * @param obj   Target label widget.
 * @param text  Null-terminated UTF-8 string. The widget allocates its own copy.
 */
void mgui_widget_label_set_text(mgui_widget_t* obj, const char* text);

/**
 * Selects the built-in font used to render a label.
 * @param obj        Target label widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_label_set_font_type(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/**
 * Assigns an arbitrary user-provided font to a label.
 * Use this to apply any number of custom fonts without modifying the built-in
 * font list.  Each label can hold its own font pointer, so multiple labels
 * can each use a different custom font simultaneously.
 *
 * @param obj   Target label widget.
 * @param font  Pointer to a mgui_font_t in user code (e.g. &Roboto_Regular_30pt_2bpp).
 *              Pass NULL to fall back to the default font.
 */
void mgui_widget_label_set_custom_font(mgui_widget_t* obj, const mgui_font_t* font);

/* ── Checkbox ─────────────────────────────────────────────────────────────── */

/**
 * Returns whether a checkbox is currently checked.
 * @param obj  Target checkbox widget.
 * @return     true if checked, false if unchecked.
 */
bool mgui_widget_checkbox_is_checked(mgui_widget_t* obj);

/**
 * Programmatically sets the checked state of a checkbox.
 * @param obj      Target checkbox widget.
 * @param checked  true = checked, false = unchecked.
 */
void mgui_widget_checkbox_set_checked(mgui_widget_t* obj, bool checked);

/**
 * Sets the label text shown to the right of a checkbox.
 * @param obj   Target checkbox widget.
 * @param text  Null-terminated string. The widget copies the text internally.
 */
void mgui_widget_checkbox_set_text(mgui_widget_t* obj, const char* text);

/**
 * Sets the foreground colour of a checkbox's label text.
 * @param obj    Target checkbox widget.
 * @param color  Text colour.
 */
void mgui_widget_checkbox_set_text_color(mgui_widget_t* obj, mgui_color_t color);

/**
 * Sets the pixel size of the tick-box square.
 * @param obj   Target checkbox widget.
 * @param size  Side length of the box in pixels.
 */
void mgui_widget_checkbox_box_size(mgui_widget_t* obj, uint8_t size);

/**
 * Selects the built-in font used for a checkbox's label.
 * @param obj        Target checkbox widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_checkbox_set_font_type(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/* ── Radio button ─────────────────────────────────────────────────────────── */

/**
 * Allocates a new radio-button group.
 * Assign this group to multiple radio buttons to make them mutually exclusive.
 * @return  Pointer to the new group, or NULL on allocation failure.
 */
mgui_radio_group_t* mgui_widget_radio_group_create(void);

/**
 * Sets the label text shown to the right of a radio button.
 * @param obj   Target radio button widget.
 * @param text  Null-terminated string. The widget copies the text internally.
 */
void mgui_widget_radio_button_set_text(mgui_widget_t* obj, const char* text);

/**
 * Sets the foreground colour of a radio button's label text.
 * @param obj    Target radio button widget.
 * @param color  Text colour.
 */
void mgui_widget_radio_button_set_text_color(mgui_widget_t* obj, mgui_color_t color);

/**
 * Assigns a radio button to a group so selecting it deselects the others.
 * @param obj    Target radio button widget.
 * @param group  Group created with mgui_widget_radio_group_create().
 */
void mgui_widget_radio_button_set_group(mgui_widget_t* obj, mgui_radio_group_t* group);

/**
 * Programmatically selects or deselects a radio button.
 * Selecting a button automatically deselects others in the same group.
 * @param obj      Target radio button widget.
 * @param checked  true = selected, false = deselected.
 */
void mgui_widget_radio_button_set_checked(mgui_widget_t* obj, bool checked);

/* ── Slider ───────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_SLIDER
/**
 * Sets the current value of a slider, clamped to its configured range.
 * @param obj    Target slider widget.
 * @param value  New position value (must be within [min_value, max_value]).
 */
void mgui_widget_slider_set_value(mgui_widget_t* obj, int16_t value);

/**
 * Returns the current value of a slider.
 * @param obj  Target slider widget.
 * @return     Current position value within [min_value, max_value].
 */
int16_t mgui_widget_slider_get_value(mgui_widget_t* obj);

/**
 * Sets the orientation of a slider.
 * @param obj          Target slider widget.
 * @param orientation  MGUI_SLIDER_HORIZONTAL or MGUI_SLIDER_VERTICAL.
 */
void mgui_widget_slider_set_orientation(mgui_widget_t* obj, mgui_slider_orientation_t orientation);

/**
 * Sets the pixel diameter of the slider drag knob.
 * @param obj   Target slider widget.
 * @param size  Knob diameter in pixels.
 */
void mgui_widget_slider_set_knob_size(mgui_widget_t* obj, uint8_t size);

/**
 * Sets the pixel thickness of the slider track bar.
 * @param obj        Target slider widget.
 * @param thickness  Track thickness in pixels.
 */
void mgui_widget_slider_set_track_thickness(mgui_widget_t* obj, uint8_t thickness);

/**
 * Sets the colours of the slider's three visual elements.
 * @param obj          Target slider widget.
 * @param track_color  Colour of the unfilled track.
 * @param knob_color   Colour of the draggable knob.
 * @param fill_color   Colour of the filled (active) portion of the track.
 */
void mgui_widget_slider_set_colors(mgui_widget_t* obj, mgui_color_t track_color, mgui_color_t knob_color, mgui_color_t fill_color);

/**
 * Sets the minimum and maximum value range of a slider.
 * @param obj        Target slider widget.
 * @param min_value  Minimum (leftmost / bottom) value.
 * @param max_value  Maximum (rightmost / top) value.
 */
void mgui_widget_slider_set_range(mgui_widget_t* obj, int16_t min_value, int16_t max_value);
#endif

/* ── Arc ──────────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_ARC
/**
 * Sets the angular sweep of an arc widget.
 * @param obj          Target arc widget.
 * @param start_angle  Start angle in degrees (0 = 12 o'clock, clockwise).
 * @param end_angle    End angle in degrees.
 */
void mgui_widget_arc_set_angles(mgui_widget_t* obj, int16_t start_angle, int16_t end_angle);

/**
 * Sets the stroke thickness of an arc.
 * @param obj        Target arc widget.
 * @param thickness  Stroke thickness in pixels.
 */
void mgui_widget_arc_set_thickness(mgui_widget_t* obj, uint8_t thickness);

/**
 * Sets the outer radius of an arc.
 * @param obj     Target arc widget.
 * @param radius  Outer radius in pixels.
 */
void mgui_widget_arc_set_radius(mgui_widget_t* obj, int16_t radius);

/**
 * Enables or disables rounded (cap) endpoints on the arc stroke.
 * @param obj      Target arc widget.
 * @param rounded  true = rounded caps, false = flat caps.
 */
void mgui_widget_arc_set_rounded_ends(mgui_widget_t* obj, bool rounded);

/**
 * Makes the arc draggable as an interactive value input.
 * @param obj          Target arc widget.
 * @param interactive  true = touch/drag enabled, false = display only.
 */
void mgui_widget_arc_set_interactive(mgui_widget_t* obj, bool interactive);

/**
 * Sets the current value of an interactive arc, clamped to its range.
 * @param obj    Target arc widget.
 * @param value  New value within [min_value, max_value].
 */
void mgui_widget_arc_set_value(mgui_widget_t* obj, int16_t value);

/**
 * Returns the current value of an interactive arc.
 * @param obj  Target arc widget.
 * @return     Current value within [min_value, max_value].
 */
int16_t mgui_widget_arc_get_value(mgui_widget_t* obj);

/**
 * Sets the minimum and maximum value range of an interactive arc.
 * @param obj        Target arc widget.
 * @param min_value  Value corresponding to start_angle.
 * @param max_value  Value corresponding to end_angle.
 */
void mgui_widget_arc_set_range(mgui_widget_t* obj, int16_t min_value, int16_t max_value);

/**
 * Sets the pixel diameter of the arc's drag knob indicator.
 * @param obj   Target arc widget.
 * @param size  Knob diameter in pixels.
 */
void mgui_widget_arc_set_knob_size(mgui_widget_t* obj, uint8_t size);

/**
 * Sets the background track and active progress colours of an arc.
 * @param obj               Target arc widget.
 * @param background_color  Colour of the unfilled background track.
 * @param progress_color    Colour of the filled progress stroke.
 */
void mgui_widget_arc_set_colors(mgui_widget_t* obj, mgui_color_t background_color, mgui_color_t progress_color, mgui_color_t knob_color);
#endif

/* ── Dropdown ─────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_DROPDOWN
/**
 * Assigns the list of selectable items to a dropdown widget.
 * @param obj    Target dropdown widget.
 * @param items  Array of null-terminated strings (must stay valid for widget lifetime).
 * @param count  Number of entries in the array.
 */
void mgui_widget_dropdown_set_items(mgui_widget_t* obj, const char** items, int16_t count);

/**
 * Programmatically selects an item in a dropdown.
 * @param obj    Target dropdown widget.
 * @param index  Zero-based item index to select.
 */
void mgui_widget_dropdown_set_selected(mgui_widget_t* obj, int16_t index);

/**
 * Returns the zero-based index of the currently selected dropdown item.
 * @param obj  Target dropdown widget.
 * @return     Selected index, or -1 if nothing is selected.
 */
int16_t mgui_widget_dropdown_get_selected(mgui_widget_t* obj);

/**
 * Returns the text string of the currently selected dropdown item.
 * @param obj  Target dropdown widget.
 * @return     Pointer into the items array, or NULL if nothing is selected.
 */
const char* mgui_widget_dropdown_get_selected_text(mgui_widget_t* obj);

/**
 * Selects the built-in font used to render dropdown item text.
 * @param obj        Target dropdown widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_dropdown_set_font(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/**
 * Sets the foreground (text) colour of dropdown item labels.
 * @param obj    Target dropdown widget.
 * @param color  Text colour applied to all items in the list.
 */
void mgui_widget_dropdown_set_font_color(mgui_widget_t* obj, mgui_color_t color);
/**
 * Sets the pixel height of each row in the open dropdown list.
 * @param obj     Target dropdown widget.
 * @param height  Row height in pixels.
 */
void mgui_widget_dropdown_set_item_height(mgui_widget_t* obj, int16_t height);

/**
 * Limits how many items are visible at once before the list scrolls.
 * @param obj          Target dropdown widget.
 * @param max_visible  Maximum number of simultaneously visible rows.
 */
void mgui_widget_dropdown_set_max_visible_items(mgui_widget_t* obj, int16_t max_visible);
#endif

/* ── Progress bar ─────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_PROGRESS_BAR
/**
 * Sets the minimum and maximum value range of a progress bar.
 * @param obj        Target progress bar widget.
 * @param min_value  Value shown at 0 % fill.
 * @param max_value  Value shown at 100 % fill.
 */
void mgui_widget_progress_bar_set_range(mgui_widget_t* obj, int16_t min_value, int16_t max_value);

/**
 * Sets the current fill value of a progress bar, clamped to its range.
 * @param obj    Target progress bar widget.
 * @param value  New value within [min_value, max_value].
 */
void mgui_widget_progress_bar_set_value(mgui_widget_t* obj, int16_t value);

/**
 * Sets the fill direction of a progress bar.
 * @param obj          Target progress bar widget.
 * @param orientation  Horizontal (left→right) or vertical (bottom→top).
 */
void mgui_widget_progress_bar_set_orientation(mgui_widget_t* obj, mgui_progress_bar_orientation_t orientation);

/**
 * Shows or hides the percentage label drawn over the progress bar.
 * @param obj   Target progress bar widget.
 * @param show  true = draw percentage text, false = hide it.
 */
void mgui_widget_progress_bar_show_percentage(mgui_widget_t* obj, bool show);

/**
 * Sets the fill colour of the progress bar indicator.
 * @param obj    Target progress bar widget.
 * @param color  Fill colour.
 */
void mgui_widget_progress_bar_set_bar_color(mgui_widget_t* obj, mgui_color_t color);

/**
 * Selects the built-in font used for the percentage label.
 * @param obj        Target progress bar widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_progress_bar_set_font(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/**
 * Controls where the percentage text is drawn.
 * @param obj     Target progress bar widget.
 * @param on_bar  true = text inside the bar, false = text above/beside the bar.
 */
void mgui_widget_progress_bar_set_text_on_bar(mgui_widget_t* obj, bool on_bar);
#endif

/* ── Roller ───────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_ROLLER
/**
 * Assigns the list of selectable items to a roller widget.
 * @param obj    Target roller widget.
 * @param items  Array of null-terminated strings (must stay valid for widget lifetime).
 * @param count  Number of entries in the array.
 */
void mgui_widget_roller_set_items(mgui_widget_t* obj, const char** items, int16_t count);

/**
 * Programmatically scrolls the roller to the given item.
 * @param obj    Target roller widget.
 * @param index  Zero-based index of the item to centre.
 */
void mgui_widget_roller_set_selected(mgui_widget_t* obj, int16_t index);

/**
 * Returns the zero-based index of the currently centred roller item.
 * @param obj  Target roller widget.
 * @return     Selected index, or -1 if the roller is empty.
 */
int16_t mgui_widget_roller_get_selected(mgui_widget_t* obj);

/**
 * Returns the text string of the currently centred roller item.
 * @param obj  Target roller widget.
 * @return     Pointer into the items array, or NULL if the roller is empty.
 */
const char* mgui_widget_roller_get_selected_text(mgui_widget_t* obj);

/**
 * @deprecated Use mgui_widget_roller_set_visible_count() instead.
 * @param obj     Target roller widget.
 * @param height  Legacy row height parameter (ignored internally).
 */
void mgui_widget_roller_set_item_height(mgui_widget_t* obj, int16_t height);

/**
 * Sets how many items are visible in the roller at one time.
 * @param obj    Target roller widget.
 * @param count  Number of simultaneously visible rows (odd values look best).
 */
void mgui_widget_roller_set_visible_count(mgui_widget_t* obj, int16_t count);

/**
 * Selects the built-in font used for roller item text.
 * @param obj        Target roller widget.
 * @param font_type  One of the MGUI_FONT_* constants.
 */
void mgui_widget_roller_set_font(mgui_widget_t* obj, mgui_builtin_font_t font_type);

/**
 * Enables or disables infinite (wrapping) scroll behaviour.
 * @param obj       Target roller widget.
 * @param infinite  true = wrap around at both ends, false = stop at boundaries.
 */
void mgui_widget_roller_set_infinite_scroll(mgui_widget_t* obj, bool infinite);

/**
 * Sets the highlight colour of the selected (centre) roller item.
 * @param obj    Target roller widget.
 * @param color  Highlight / selection colour.
 */
void mgui_widget_roller_set_highlight_color(mgui_widget_t* obj, mgui_color_t color);
#endif

/* ── Text edit ────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_TEXTEDIT
/**
 * Sets the text content of a text-edit widget, replacing any existing text.
 * @param obj   Target text-edit widget.
 * @param text  Null-terminated string (truncated to the widget's internal capacity).
 */
void mgui_widget_textedit_set_text(mgui_widget_t* obj, const char* text);

/**
 * Returns a read-only pointer to the current text in a text-edit widget.
 * @param obj  Target text-edit widget.
 * @return     Null-terminated string from the internal buffer. Do not free or modify.
 */
const char* mgui_widget_textedit_get_text(mgui_widget_t* obj);

/**
 * Links a keypad widget to a text-edit so tapping the text-edit opens the keypad.
 * Compatible keypad types: MGUI_WIDGET_NUMKEYPAD, MGUI_WIDGET_ALPHANUM_KEYBOARD, MGUI_WIDGET_CALENDAR.
 * @param textedit  Target text-edit widget.
 * @param keyboard  Keypad widget to open on click, or NULL to detach.
 */
void mgui_widget_textedit_set_keypad(mgui_widget_t* textedit, mgui_widget_t* keyboard);

/**
 * Appends a single character to the text-edit buffer.
 * No-op if the buffer is at capacity.
 * @param obj  Target text-edit widget.
 * @param c    Character to append.
 */
void mgui_widget_textedit_append_char(mgui_widget_t* obj, char c);

/**
 * Deletes the last character from the text-edit buffer (backspace behaviour).
 * No-op if the buffer is already empty.
 * @param obj  Target text-edit widget.
 */
void mgui_widget_textedit_delete_char(mgui_widget_t* obj);

/**
 * Clears the entire text-edit buffer, leaving it empty.
 * @param obj  Target text-edit widget.
 */
void mgui_widget_textedit_clear(mgui_widget_t* obj);

/**
 * Copies a finished value from an associated keypad into the text-edit buffer.
 * Typically called by the keypad's "Done" / "OK" handler.
 * @param textedit  Target text-edit widget.
 * @param value     Null-terminated string to commit.
 */
void mgui_widget_textedit_apply_value(mgui_widget_t* textedit, const char* value);

/**
 * Sets placeholder text that is shown in gray when the text-edit buffer is empty.
 * Disappears as soon as the user types the first character.
 * @param obj          Target text-edit widget.
 * @param placeholder  Null-terminated string literal (pointer is stored, not copied).
 */
void mgui_widget_textedit_set_placeholder(mgui_widget_t* obj, const char* placeholder);
#endif

/* ── Numeric keypad ───────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_NUM_KEYPAD
/**
 * Pre-loads a value string into the numeric keypad display buffer.
 * Call this before making the keypad visible to show a default / existing value.
 * @param obj            Target numeric keypad widget.
 * @param initial_value  Null-terminated numeric string (e.g. "42.5").
 */
void mgui_widget_numkeypad_load_value(mgui_widget_t* obj, const char* initial_value);

/**
 * Returns the current value string shown on the numeric keypad display.
 * @param obj  Target numeric keypad widget.
 * @return     Null-terminated string from the internal display buffer. Do not free it.
 */
const char* mgui_widget_numkeypad_get_value(mgui_widget_t* obj);
#endif

/* ── Alphanumeric keyboard ────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_ALPHANUM_KEYBOARD
/**
 * Pre-loads a value string into the alphanumeric keyboard display buffer.
 * Call this before making the keyboard visible to show a default / existing value.
 * @param obj            Target alphanumeric keyboard widget.
 * @param initial_value  Null-terminated string to pre-fill.
 */
void mgui_widget_alphanum_keyboard_load_value(mgui_widget_t* obj, const char* initial_value);
#endif

/* ── Calendar ─────────────────────────────────────────────────────────────── */

/**
 * Sets the "today" date that is highlighted on a calendar widget.
 * @param obj    Target calendar widget.
 * @param year   Full year, e.g. 2026.
 * @param month  Month 1–12.
 * @param day    Day 1–31.
 */
void mgui_widget_calendar_set_today_date(mgui_widget_t* obj, uint16_t year, uint8_t month, uint8_t day);

/* ── Toggle button ────────────────────────────────────────────────────────── */

/**
 * Returns whether a toggle button is currently in the ON state.
 * @param obj  Target toggle button widget.
 * @return     true if ON, false if OFF.
 */
bool mgui_widget_toggle_button_is_checked(mgui_widget_t* obj);

/**
 * Programmatically sets the ON/OFF state of a toggle button.
 * @param obj      Target toggle button widget.
 * @param checked  true = ON, false = OFF.
 */
void mgui_widget_toggle_button_set_checked(mgui_widget_t* obj, bool checked);

/**
 * Sets the three colours used to render a toggle button.
 * @param obj        Target toggle button widget.
 * @param on_color   Track colour when the button is in the ON state.
 * @param off_color  Track colour when the button is in the OFF state.
 * @param knob_color Colour of the sliding knob indicator.
 */
void mgui_widget_toggle_button_set_colors(mgui_widget_t* obj, mgui_color_t on_color, mgui_color_t off_color, mgui_color_t knob_color);

/* ── Message box ──────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_MESSAGEBOX
/**
 * Sets the caption and body text of a message-box widget.
 * @param obj      Target message-box widget.
 * @param caption  Null-terminated title string shown in the header bar.
 * @param message  Null-terminated body string shown in the content area.
 */
void mgui_widget_messagebox_set_text(mgui_widget_t* obj, const char* caption, const char* message);

/**
 * Sets the colours of the three message-box regions.
 * @param obj            Target message-box widget.
 * @param caption_color  Background colour of the caption / header bar.
 * @param ok_color       Background colour of the OK / confirm button.
 * @param cancel_color   Background colour of the Cancel / dismiss button.
 */
void mgui_widget_messagebox_set_colors(mgui_widget_t* obj, mgui_color_t caption_color, mgui_color_t ok_color, mgui_color_t cancel_color);

/**
 * Makes the message box visible and sets it as the active touch group (modal).
 * @param obj  Target message-box widget.
 */
void mgui_widget_messagebox_show(mgui_widget_t* obj);
#endif

/* ── Waveform ─────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_WAVEFORM
/**
 * Appends a new sample to the waveform scroll buffer and shifts the display left.
 * @param obj    Target waveform widget.
 * @param value  Sample amplitude, within the widget's configured Y range.
 */
void mgui_widget_waveform_add_point(mgui_widget_t* obj, int16_t value);

/**
 * Sets the colour of the waveform trace line.
 * @param obj    Target waveform widget.
 * @param color  Trace line colour.
 */
void mgui_widget_waveform_set_line_color(mgui_widget_t* obj, mgui_color_t color);
#endif

/* ── Bar chart ────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_BAR_CHART
/**
 * Sets the total number of bars in the chart.
 * Must be called before setting values or per-bar properties.
 * @param obj       Target bar chart widget.
 * @param num_bars  Total bar count.
 */
void mgui_widget_bar_chart_set_num_bars(mgui_widget_t* obj, uint8_t num_bars);

/**
 * Sets the orientation (vertical columns / horizontal bars) of the chart.
 * @param obj          Target bar chart widget.
 * @param orientation  Vertical or horizontal layout constant.
 */
void mgui_widget_bar_chart_set_orientation(mgui_widget_t* obj, mgui_bar_chart_orientation_t orientation);

/**
 * Updates all bar values from an array.
 * @param obj    Target bar chart widget.
 * @param values Array of int16_t values; length must equal the configured bar count.
 * @param count  Number of elements in the array.
 */
void mgui_widget_bar_chart_set_values(mgui_widget_t* obj, const int16_t* values, int16_t count);

/**
 * Sets the axis label string for a single bar.
 * @param obj    Target bar chart widget.
 * @param index  Zero-based bar index.
 * @param label  Null-terminated label string (pointer stored, not copied).
 */
void mgui_widget_bar_chart_set_bar_label(mgui_widget_t* obj, int16_t index, const char* label);

/**
 * Sets the minimum and maximum value range for the chart axis.
 * @param obj        Target bar chart widget.
 * @param min_value  Value at the axis origin (0 % height).
 * @param max_value  Value at the axis top (100 % height).
 */
void mgui_widget_bar_chart_set_range(mgui_widget_t* obj, int16_t min_value, int16_t max_value);

/**
 * Shows or hides the bar axis labels.
 * @param obj   Target bar chart widget.
 * @param show  true = draw labels, false = hide them.
 */
void mgui_widget_bar_chart_show_labels(mgui_widget_t* obj, bool show);

/**
 * Shows or hides the background grid lines.
 * @param obj   Target bar chart widget.
 * @param show  true = draw grid, false = hide it.
 */
void mgui_widget_bar_chart_show_grid(mgui_widget_t* obj, bool show);

/**
 * Sets the value display mode (e.g. value shown inside / above each bar).
 * @param obj   Target bar chart widget.
 * @param mode  Value display mode constant.
 */
void mgui_widget_bar_chart_set_value_mode(mgui_widget_t* obj, mgui_bar_chart_orientation_t mode);

/**
 * Sets the fill colour of a single bar.
 * @param obj    Target bar chart widget.
 * @param index  Zero-based bar index.
 * @param color  Fill colour for that bar.
 */
void mgui_widget_bar_chart_set_bar_color(mgui_widget_t* obj, int16_t index, mgui_color_t color);

/**
 * Sets the pixel width of each bar (applies to all bars uniformly).
 * @param obj    Target bar chart widget.
 * @param width  Bar width in pixels.
 */
void mgui_widget_bar_chart_set_bar_width(mgui_widget_t* obj, int16_t width);

/**
 * Sets the title string displayed above the chart.
 * @param obj    Target bar chart widget.
 * @param title  Null-terminated title string (pointer stored, not copied).
 */
void mgui_widget_bar_chart_set_title(mgui_widget_t* obj, const char* title);
#endif

/* ── Pie chart ────────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_PIE_CHART
/**
 * Sets the total number of slices in the pie chart.
 * Must be called before setting values or per-slice properties.
 * @param obj         Target pie chart widget.
 * @param num_slices  Total slice count.
 */
void mgui_widget_pie_chart_set_num_slices(mgui_widget_t* obj, uint8_t num_slices);

/**
 * Updates all slice values from an array (proportions are calculated automatically).
 * @param obj    Target pie chart widget.
 * @param values Array of int16_t values; length must equal the configured slice count.
 * @param count  Number of elements in the array.
 */
void mgui_widget_pie_chart_set_values(mgui_widget_t* obj, const int16_t* values, int16_t count);

/**
 * Sets the fill colour of a single pie slice.
 * @param obj    Target pie chart widget.
 * @param index  Zero-based slice index.
 * @param color  Fill colour for that slice.
 */
void mgui_widget_pie_chart_set_slice_color(mgui_widget_t* obj, int16_t index, mgui_color_t color);

/**
 * Sets the label string of a single pie slice.
 * @param obj    Target pie chart widget.
 * @param index  Zero-based slice index.
 * @param label  Null-terminated label string (pointer stored, not copied).
 */
void mgui_widget_pie_chart_set_slice_label(mgui_widget_t* obj, int16_t index, const char* label);

/**
 * Sets the visual style of the pie chart.
 * @param obj    Target pie chart widget.
 * @param style  Style constant, e.g. full circle or donut.
 */
void mgui_widget_pie_chart_set_style(mgui_widget_t* obj, gui_pie_chart_style_t style);

/**
 * Sets where slice labels are positioned.
 * @param obj   Target pie chart widget.
 * @param mode  Label position: inside slice, outside, or hidden.
 */
void mgui_widget_pie_chart_set_label_mode(mgui_widget_t* obj, gui_pie_chart_label_mode_t mode);

/**
 * Sets whether slice values are shown as raw numbers or percentages.
 * @param obj   Target pie chart widget.
 * @param mode  GUI_PIE_CHART_VALUE_RAW or GUI_PIE_CHART_VALUE_PERCENT.
 */
void mgui_widget_pie_chart_set_value_mode(mgui_widget_t* obj, gui_pie_chart_value_mode_t mode);
#endif

/* ── Image ────────────────────────────────────────────────────────────────── */

/**
 * Assigns a compressed image source to an image widget.
 * @param obj  Target image widget.
 * @param img  Pointer to a mgui_compressed_image_t descriptor (must remain valid for widget lifetime).
 */
void mgui_widget_image_set_source(mgui_widget_t* obj, const mgui_compressed_image_t* img);

/**
 * Sets the foreground and background tint colours used when decompressing and rendering an image.
 * @param obj          Target image widget.
 * @param image_color  Foreground / ink colour applied to non-transparent pixels.
 * @param bg_color     Background colour applied behind the image.
 */
void mgui_widget_image_set_color(mgui_widget_t* obj, mgui_color_t image_color, mgui_color_t bg_color);

/* ── Input ────────────────────────────────────────────────────────────────── */

/**
 * Forwards a touch or mouse event to the active widget tree.
 * @param pos          Touch/cursor position in screen coordinates.
 * @param press_state  MGUI_PRESS_DOWN, MGUI_PRESS_UP, MGUI_PRESS_DRAG, or MGUI_PRESS_IDLE.
 */
void mgui_input_device_mouse_down(mgui_point_t pos, mgui_press_state_t press_state);

/**
 * Forwards a hardware key-press event to the currently focused widget.
 * @param key  Key code (MGUI_KEY_* constant or ASCII character value).
 */
void mgui_input_device_key_down(uint32_t key);

/* ── Diagnostics ──────────────────────────────────────────────────────────── */

/**
 * Prints current and peak heap usage for all GUI allocations to the debug output.
 * Requires the GUI debug output to be enabled (DEBUG_PRINT configured).
 */
void mgui_debug_print_ram_usage(void);

/* ── Container scrollbars ──────────────────────────────────────────────────────────── */

#ifdef MGUI_WIDGET_ENABLE_CONTAINER
/**
 * Sets the height (thickness) of the horizontal scrollbar strip.
 * @param obj     Target container widget.
 * @param height  Scrollbar height in pixels. Pass 0 to restore the default (SCROLLBAR_WIDTH).
 */
void mgui_widget_container_set_hscrollbar_height(mgui_widget_t* obj, uint8_t height);

/**
 * Sets track, thumb, and arrow-button colours for the horizontal scrollbar.
 * @param obj    Target container widget.
 * @param track  Background track colour.
 * @param thumb  Draggable thumb colour.
 * @param btn    Arrow-button colour.
 */
void mgui_widget_container_set_hscrollbar_colors(mgui_widget_t* obj, mgui_color_t track, mgui_color_t thumb, mgui_color_t btn);

/**
 * Shows or hides the ◄ ► arrow buttons on the horizontal scrollbar.
 * @param obj   Target container widget.
 * @param show  true = show arrows, false = hide them.
 */
void mgui_widget_container_set_hscrollbar_show_arrows(mgui_widget_t* obj, bool show);

/**
 * Sets the width of the vertical scrollbar strip.
 * @param obj    Target container widget.
 * @param width  Scrollbar width in pixels. Pass 0 to restore the default (SCROLLBAR_WIDTH).
 */
void mgui_widget_container_set_vscrollbar_width(mgui_widget_t* obj, uint8_t width);

/**
 * Sets track, thumb, and arrow-button colours for the vertical scrollbar.
 * @param obj    Target container widget.
 * @param track  Background track colour.
 * @param thumb  Draggable thumb colour.
 * @param btn    Arrow-button colour.
 */
void mgui_widget_container_set_vscrollbar_colors(mgui_widget_t* obj, mgui_color_t track, mgui_color_t thumb, mgui_color_t btn);

/**
 * Shows or hides the ▲ ▼ arrow buttons on the vertical scrollbar.
 * @param obj   Target container widget.
 * @param show  true = show arrows, false = hide them.
 */
void mgui_widget_container_set_vscrollbar_show_arrows(mgui_widget_t* obj, bool show);
#endif

/* ── Initialisation & task loop ───────────────────────────────────────────── */

/**
 * Initialises the GUI engine. Must be called once.
 * @param width                 Screen width in pixels.
 * @param height                Screen height in pixels.
 * @param mgui_config_buffer_size_kb  Size of the render buffer in kilobytes.
 * @param freq_of_task_execution  Frequency at which mgui_task_execute() is called, in Hz.
 *                              Used internally to derive timing thresholds (e.g. click-hold detection).
 */
void mgui_init(int16_t width, int16_t height, uint32_t mgui_config_buffer_size_kb, uint32_t freq_of_task_execution);


/**
 * Schedules a widget to be redrawn on the next mgui_task_execute() cycle.
 * @param max  Maximum number of pending redraw tasks to process per cycle. 
 */
void mgui_task_per_cycle(uint32_t max);

/**
 * Processes one cycle of the GUI task queue — call this repeatedly from your main loop or RTOS task.
 * Draws up to task_per_cycle pending widgets and flushes the display if the queue empties.
 */
void mgui_task_execute(void);

/**
 * Moves input focus to the specified widget and triggers a visual focus indicator redraw.
 * @param obj  Widget to focus. Pass NULL to clear focus without setting a new target.
 */
void mgui_widget_focus_on(mgui_widget_t* obj);

#endif /* _MGUI_INTERFACE_H */