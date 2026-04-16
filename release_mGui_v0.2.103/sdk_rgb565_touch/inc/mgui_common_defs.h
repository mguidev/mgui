#/*
 * mGui- mgui_common_defs.h
 * Copyright (c) 2026 mGui.dev
 * Licensed under the MIT License.
 * See LICENSE file for details.
 */

/**
 * @file    mgui_common_defs.h
 * @brief   Shared type definitions, configuration macros, and colour constants
 *          for the mGui library.
 *
 * This header is the single source of truth for:
 *   - Feature-enable guards     (MGUI_WIDGET_ENABLE_*)  
 *   - Widget type identifiers   (mgui_widget_type_t)
 *   - Event and press-state IDs (mgui_event_t, mgui_press_state_t)
 *   - Alignment flags           (mgui_align_t)
 *   - Colour format selection   (MGUI_COLOR_FORMAT_*)
 *   - Colour constants          (MGUI_COLOR_*)
 *   - Key codes, font IDs, and supporting structures
 *
 * Include this file indirectly through mgui_interface.h — do not include it
 * directly in application code unless absolutely necessary.
 */

#ifndef _MGUI_COMMON_DEFS_H
#define _MGUI_COMMON_DEFS_H
#include <stdint.h>
#include <stdbool.h>


/* ── Optional widget modules ──────────────────────────────────────────────── */
/* Comment out any line below to exclude that widget and reclaim flash/RAM.   */
#define MGUI_WIDGET_ENABLE_RADIO_BUTTON
#define MGUI_WIDGET_ENABLE_SLIDER
#define MGUI_WIDGET_ENABLE_ARC
#define MGUI_WIDGET_ENABLE_DROPDOWN
#define MGUI_WIDGET_ENABLE_PROGRESS_BAR
#define MGUI_WIDGET_ENABLE_ROLLER
#define MGUI_WIDGET_ENABLE_TEXTEDIT
#define MGUI_WIDGET_ENABLE_NUM_KEYPAD // ~6Kb
#define MGUI_WIDGET_ENABLE_ALPHANUM_KEYBOARD // ~8Kb
#define MGUI_WIDGET_ENABLE_MESSAGEBOX
#define MGUI_WIDGET_ENABLE_WAVEFORM
#define MGUI_WIDGET_ENABLE_IMAGE
#define MGUI_WIDGET_ENABLE_CONTAINER
#define MGUI_WIDGET_ENABLE_CALENDAR // ~14Kb
//#define MGUI_WIDGET_ENABLE_BAR_CHART // 8Kb
//#define MGUI_WIDGET_ENABLE_PIE_CHART // ~10Kb


/* ── Core types (forward declarations) ───────────────────────────────────── */

/** Opaque widget handle. All API functions accept a pointer to this type. */
typedef struct _mgui_obj mgui_widget_t;

/* ── Widget type identifiers ──────────────────────────────────────────────── */

/** Numeric tag returned by mgui_allocate_widget() and used internally.
 *  Do not compare against raw integers — use the MGUI_WIDGET_* constants. */
typedef uint8_t mgui_widget_type_t;
enum {
    MGUI_WIDGET_SCREEN = 0,
    MGUI_WIDGET_BOX,
    MGUI_WIDGET_CIRCLE,
    MGUI_WIDGET_LINE,
    MGUI_WIDGET_LABEL,
    MGUI_WIDGET_IMAGE,
    MGUI_WIDGET_BUTTON,
    MGUI_WIDGET_TOGGLE_BUTTON,
    MGUI_WIDGET_CHECKBOX,
    MGUI_WIDGET_RADIO_BUTTON,
    MGUI_WIDGET_SLIDER,
    MGUI_WIDGET_ARC,
    MGUI_WIDGET_DROPDOWN,
    MGUI_WIDGET_PROGRESS_BAR,
    MGUI_WIDGET_ROLLER,
    MGUI_WIDGET_TEXTEDIT,
    MGUI_WIDGET_NUMKEYPAD,
    MGUI_WIDGET_ALPHANUM_KEYBOARD,
    MGUI_WIDGET_CALENDAR,
    MGUI_WIDGET_MESSAGEBOX,
    MGUI_WIDGET_WAVEFORM,
    MGUI_WIDGET_BAR_CHART,
    MGUI_WIDGET_PIE_CHART,
    MGUI_WIDGET_CONTAINER,
    MGUI_WIDGET_3D,
};

/* ── Event flags ──────────────────────────────────────────────────────────── */

/** Bitmask type passed to mgui_event_callback_t. Multiple flags may be set. */
typedef uint16_t mgui_event_t;
#define MGUI_EVENT_CLICKED               0x0001  /**< Short tap / click completed.                */
#define MGUI_EVENT_CLICK_HOLD            0x0002  /**< Press held past the hold-time threshold.     */
#define MGUI_EVENT_SLIDE                 0x0004  /**< Drag / slide in progress (sliders, etc.).    */
#define MGUI_EVENT_CHANGE                0x0008  /**< Value changed (slider, roller, dropdown, …). */
#define MGUI_EVENT_PRESS_DOWN            0x0010  /**< Fired immediately on touch / mouse down.     */
#define MGUI_EVENT_PRESS_UP              0x0020  /**< Fired on touch / mouse release.              */
#define MGUI_EVENT_CLICK_HOLD_CONTINUOUS 0x0040  /**< Fires repeatedly while the hold is active.  */

#define MGUI_EVENT_OK                    0x1000  /**< Message-box OK button confirmed.             */
#define MGUI_EVENT_CANCEL                0x2000  /**< Message-box Cancel button pressed.           */

/* ── Touch / pointer press states ────────────────────────────────────────── */

/** State passed to mgui_input_device_mouse_down(). */
typedef enum {
    MGUI_PRESS_IDLE = 0, /**< No active touch or mouse button.               */
    MGUI_PRESS_DOWN,     /**< Initial contact / button-down event.            */
    MGUI_PRESS_DRAG,     /**< Contact held and moved (drag in progress).      */
    MGUI_PRESS_UP        /**< Contact released / button-up event.             */
} mgui_press_state_t;

/* ── Alignment flags ─────────────────────────────────────────────────────── */
/* Flags may be combined with bitwise OR, e.g. MGUI_ALIGN_TOP | MGUI_ALIGN_RIGHT. */

/** Bitmask type accepted by mgui_widget_align(). */
typedef uint16_t mgui_align_t;
enum {
    MGUI_ALIGN_NONE          = 0x00,

    /* Horizontal: position within the parent. */
    MGUI_ALIGN_LEFT          = 0x01,  /**< Flush to the parent's left edge.          */
    MGUI_ALIGN_CENTER_H      = 0x02,  /**< Horizontally centred.                     */
    MGUI_ALIGN_RIGHT         = 0x04,  /**< Flush to the parent's right edge.         */

    /* Vertical: position within the parent. */
    MGUI_ALIGN_TOP           = 0x10,  /**< Flush to the parent's top edge.           */
    MGUI_ALIGN_CENTER_V      = 0x20,  /**< Vertically centred.                       */
    MGUI_ALIGN_BOTTOM        = 0x40,  /**< Flush to the parent's bottom edge.        */

    /* Relative: position with respect to a reference widget. */
    MGUI_ALIGN_RIGHT_OF      = 0x100, /**< Place immediately to the right of ref.    */
    MGUI_ALIGN_LEFT_OF       = 0x200, /**< Place immediately to the left of ref.     */
    MGUI_ALIGN_BELOW         = 0x400, /**< Place immediately below ref.              */
    MGUI_ALIGN_ABOVE         = 0x800, /**< Place immediately above ref.              */

    /* Convenience combinations. */
    MGUI_ALIGN_CENTER        = MGUI_ALIGN_CENTER_H | MGUI_ALIGN_CENTER_V,
    MGUI_ALIGN_TOP_LEFT      = MGUI_ALIGN_TOP | MGUI_ALIGN_LEFT,
    MGUI_ALIGN_TOP_CENTER    = MGUI_ALIGN_TOP | MGUI_ALIGN_CENTER_H,
    MGUI_ALIGN_TOP_RIGHT     = MGUI_ALIGN_TOP | MGUI_ALIGN_RIGHT,
    MGUI_ALIGN_CENTER_LEFT   = MGUI_ALIGN_CENTER_V | MGUI_ALIGN_LEFT,
    MGUI_ALIGN_CENTER_RIGHT  = MGUI_ALIGN_CENTER_V | MGUI_ALIGN_RIGHT,
    MGUI_ALIGN_BOTTOM_LEFT   = MGUI_ALIGN_BOTTOM | MGUI_ALIGN_LEFT,
    MGUI_ALIGN_BOTTOM_CENTER = MGUI_ALIGN_BOTTOM | MGUI_ALIGN_CENTER_H,
    MGUI_ALIGN_BOTTOM_RIGHT  = MGUI_ALIGN_BOTTOM | MGUI_ALIGN_RIGHT,
};

//┌─────────────────────────────────────────┐
//│ [TL]      [TOP-CENTER]           [TR]   │  Top row
//│                                          │
//│[L]                                  [R]  │  Middle row (vertically centered)
//│[P]         [CENTER]                 [P]  │
//│[A]                                  [A]  │
//│[N]                                  [N]  │
//│[E]                                  [E]  │
//│[L]                                  [L]  │
//│                                          │
//│ [BL]     [BOTTOM-CENTER]          [BR]   │  Bottom row
//└─────────────────────────────────────────┘


/* ── Colour format selection ──────────────────────────────────────────────── */
/* Pre-configured for MGUI_COLOR_FORMAT_RGB565. Do not change — must match the pre-built library. */
#define MGUI_COLOR_FORMAT_RGB565      // 16-bit: 5-6-5 bits (no alpha)
//#define MGUI_COLOR_FORMAT_ARGB1555    // 16-bit: 1-5-5-5 bits (1-bit alpha)
//#define MGUI_COLOR_FORMAT_RGB888      // 24-bit: 8-8-8 bits (no alpha)
//#define MGUI_COLOR_FORMAT_ARGB8888    // 32-bit: 8-8-8-8 bits (default)
//#define MGUI_COLOR_FORMAT_RGBA8888    // 32-bit: 8-8-8-8 bits (alpha last)
//#define MGUI_COLOR_FORMAT_BGRA8888    // 32-bit: 8-8-8-8 bits (BGR order, alpha last)
//#define MGUI_COLOR_FORMAT_ABGR8888    // 32-bit: 8-8-8-8 bits (BGR order, alpha first)
//#define MGUI_COLOR_FORMAT_ARGB4444    // 16-bit: 4-4-4-4 bits
//#define MGUI_COLOR_FORMAT_L8          // 8-bit: grayscale/luminance
//#define MGUI_COLOR_FORMAT_I8          // 8-bit: indexed (requires palette) // tested
//#define MGUI_COLOR_FORMAT_I4          // 4-bit: indexed (requires palette) // not tested
//#define MGUI_COLOR_FORMAT_I1          // 1-bit: monochrome (requires palette) // not tested


#if defined(MGUI_COLOR_FORMAT_RGB565)
    // RGB565: 16-bit packed format
    typedef union {
        uint16_t value;
        struct {
            uint16_t blue  : 5;
            uint16_t green : 6;
            uint16_t red   : 5;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 2
    
#elif defined(MGUI_COLOR_FORMAT_ARGB1555)
    // ARGB1555: 16-bit format with 1-bit alpha
    typedef union {
        uint16_t value;
        struct {
            uint16_t blue  : 5;
            uint16_t green : 5;
            uint16_t red   : 5;
            uint16_t alpha : 1;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 2
    
#elif defined(MGUI_COLOR_FORMAT_RGB888)
    // RGB888: 24-bit format (stored in 32-bit for alignment)
    typedef union {
        uint32_t value;
        struct {
            uint8_t blue;
            uint8_t green;
            uint8_t red;
            uint8_t reserved;  // Not used
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 3
    
#elif defined(MGUI_COLOR_FORMAT_ARGB8888)
    // ARGB8888: 32-bit format (alpha first)
    typedef union {
        uint32_t value;
        struct {
            uint8_t blue;
            uint8_t green;
            uint8_t red;
            uint8_t alpha;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 4
    
#elif defined(MGUI_COLOR_FORMAT_RGBA8888)
    // RGBA8888: 32-bit format (alpha last) - FIXED ORDER
    typedef union {
        uint32_t value;
        struct {
            uint8_t red;
            uint8_t green;
            uint8_t blue;
            uint8_t alpha;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 4

#elif defined(MGUI_COLOR_FORMAT_BGRA8888)
    // BGRA8888: 32-bit format (BGR order, alpha last)
    typedef union {
        uint32_t value;
        struct {
            uint8_t blue;
            uint8_t green;
            uint8_t red;
            uint8_t alpha;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 4

#elif defined(MGUI_COLOR_FORMAT_ABGR8888)
    // ABGR8888: 32-bit format (BGR order, alpha first)
    typedef union {
        uint32_t value;
        struct {
            uint8_t alpha;
            uint8_t blue;
            uint8_t green;
            uint8_t red;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 4
    
#elif defined(MGUI_COLOR_FORMAT_ARGB4444)
    // ARGB4444: 16-bit format
    typedef union {
        uint16_t value;
        struct {
            uint16_t blue  : 4;
            uint16_t green : 4;
            uint16_t red   : 4;
            uint16_t alpha : 4;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 2

#elif defined(MGUI_COLOR_FORMAT_L8)
    // L8: 8-bit grayscale
    typedef union {
        uint8_t value;
        struct {
            uint8_t luminance;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 1

#elif defined(MGUI_COLOR_FORMAT_I8)
    // I8: 8-bit indexed (requires palette)
    typedef union {
        uint8_t value;
        struct {
            uint8_t index;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 1
    extern const uint32_t gui_palette_i8[256];  // User must provide palette

#elif defined(MGUI_COLOR_FORMAT_I4)
    // I4: 4-bit indexed (requires palette)
    typedef union {
        uint8_t value;
        struct {
            uint8_t index : 4;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 0.5  // 2 pixels per byte
    extern mgui_color_t gui_palette_i4[16];   // User must provide palette

#elif defined(MGUI_COLOR_FORMAT_I1)
    // I1: 1-bit monochrome (requires palette)
    typedef union {
        uint8_t value;
        struct {
            uint8_t index : 1;
        } ch;
    } mgui_color_t;
    
    #define MGUI_COLOR_BYTES_PER_PIXEL 0.125  // 8 pixels per byte
    extern mgui_color_t gui_palette_i1[2];    // User must provide palette
    
#else
    #error "No color format defined! Define one of: MGUI_COLOR_FORMAT_RGB565, MGUI_COLOR_FORMAT_ARGB8888, etc."
#endif


#if defined(MGUI_COLOR_FORMAT_RGB565)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.value = 0x0001})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.value = 0x0000})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.value = 0xFFFF})
    #define MGUI_COLOR_RED          ((mgui_color_t){.value = 0xF800})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.value = 0x07E0})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.value = 0x001F})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.value = 0xFFE0})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.value = 0x07FF})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.value = 0xF81F})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.value = 0xFD20})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.value = 0x5819})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.value = 0x8410})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.value = 0xC618})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.value = 0x4208})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.value = 0x2965})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.value = 0x230C})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.value = 0x01F0})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.value = 0x441E})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.value = 0xE9E5})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.value = 0xFDC0})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.value = 0x2D4A})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.value = 0xE7FF})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.value = 0xE6BF})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.value = 0x9772})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.value = 0x4E5F})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.value = 0x62CD})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.value = 0xFDB8})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.value = 0x3A29})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.value = 0xFECD})

#elif defined(MGUI_COLOR_FORMAT_RGB888)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0x01, 0x02, 0x01, 0x00}})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0x00, 0x00, 0x00, 0x00}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0x00}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0x00, 0x00, 0xFF, 0x00}})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0x00, 0xFF, 0x00, 0x00}})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0x00}})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0x00, 0xFF, 0xFF, 0x00}})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0x00}})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0x00}})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0x00, 0xA5, 0xFF, 0x00}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0xCC, 0x00, 0x59, 0x00}})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0x80, 0x80, 0x80, 0x00}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xC0, 0xC0, 0xC0, 0x00}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0x40, 0x40, 0x40, 0x00}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0x2C, 0x2C, 0x2C, 0x00}})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0x63, 0x61, 0x24, 0x00}})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0x81, 0x3E, 0x02, 0x00}})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0xF7, 0x87, 0x41, 0x00}})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0x2E, 0x3F, 0xEF, 0x00}})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0x00, 0xB9, 0xFC, 0x00}})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0x52, 0xA8, 0x2D, 0x00}})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xFF, 0xFF, 0xE0, 0x00}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xFF, 0xD5, 0xE6, 0x00}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0x90, 0xEE, 0x90, 0x00}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0xFF, 0xC8, 0x4F, 0x00}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0xCD, 0x5A, 0x6A, 0x00}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xC1, 0xB6, 0xFF, 0x00}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0x4F, 0x4F, 0x2F, 0x00}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0x00, 0xD7, 0xFF, 0x00}})

#elif defined(MGUI_COLOR_FORMAT_ARGB8888)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0x01, 0x02, 0x01, 0xFF}})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0x00, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0x00, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0x00, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0x00, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0x00, 0xA5, 0xFF, 0xFF}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0xCC, 0x00, 0x59, 0xFF}})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0x80, 0x80, 0x80, 0xFF}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xC0, 0xC0, 0xC0, 0xFF}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0x40, 0x40, 0x40, 0xFF}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0x2C, 0x2C, 0x2C, 0xFF}})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0x63, 0x61, 0x24, 0xFF}})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0x81, 0x3E, 0x02, 0xFF}})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0xF7, 0x87, 0x41, 0xFF}})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0x2E, 0x3F, 0xEF, 0xFF}})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0x00, 0xB9, 0xFC, 0xFF}})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0x52, 0xA8, 0x2D, 0xFF}})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xFF, 0xFF, 0xE0, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xFF, 0xD5, 0xE6, 0xFF}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0x90, 0xEE, 0x90, 0xFF}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0xFF, 0xC8, 0x4F, 0xFF}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0xCD, 0x5A, 0x6A, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xC1, 0xB6, 0xFF, 0xFF}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0x4F, 0x4F, 0x2F, 0xFF}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0x00, 0xD7, 0xFF, 0xFF}})

#elif defined(MGUI_COLOR_FORMAT_RGBA8888)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0x01, 0x02, 0x01, 0xFF}})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0x00, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0x00, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0x00, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0x00, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0xFF, 0xA5, 0x00, 0xFF}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0x59, 0x00, 0xCC, 0xFF}})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0x80, 0x80, 0x80, 0xFF}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xC0, 0xC0, 0xC0, 0xFF}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0x40, 0x40, 0x40, 0xFF}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0x2C, 0x2C, 0x2C, 0xFF}})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0x24, 0x61, 0x63, 0xFF}})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0x02, 0x3E, 0x81, 0xFF}})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0x41, 0x87, 0xF7, 0xFF}})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0xEF, 0x3F, 0x2E, 0xFF}})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0xFC, 0xB9, 0x00, 0xFF}})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0x2D, 0xA8, 0x52, 0xFF}})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xE0, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xE6, 0xD5, 0xFF, 0xFF}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0x90, 0xEE, 0x90, 0xFF}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0x4F, 0xC8, 0xFF, 0xFF}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0x6A, 0x5A, 0xCD, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xFF, 0xB6, 0xC1, 0xFF}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0x2F, 0x4F, 0x4F, 0xFF}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0xFF, 0xD7, 0x00, 0xFF}})

#elif defined(MGUI_COLOR_FORMAT_BGRA8888)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0x01, 0x02, 0x01, 0xFF}})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0x00, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0x00, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0x00, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0x00, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0x00, 0xA5, 0xFF, 0xFF}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0xCC, 0x00, 0x59, 0xFF}})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0x80, 0x80, 0x80, 0xFF}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xC0, 0xC0, 0xC0, 0xFF}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0x40, 0x40, 0x40, 0xFF}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0x2C, 0x2C, 0x2C, 0xFF}})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0x63, 0x61, 0x24, 0xFF}})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0x81, 0x3E, 0x02, 0xFF}})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0xF7, 0x87, 0x41, 0xFF}})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0x2E, 0x3F, 0xEF, 0xFF}})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0x00, 0xB9, 0xFC, 0xFF}})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0x52, 0xA8, 0x2D, 0xFF}})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xFF, 0xFF, 0xE0, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xFF, 0xD5, 0xE6, 0xFF}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0x90, 0xEE, 0x90, 0xFF}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0xFF, 0xC8, 0x4F, 0xFF}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0xCD, 0x5A, 0x6A, 0xFF}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xC1, 0xB6, 0xFF, 0xFF}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0x4F, 0x4F, 0x2F, 0xFF}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0x00, 0xD7, 0xFF, 0xFF}})

#elif defined(MGUI_COLOR_FORMAT_ABGR8888)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0xFF, 0x01, 0x02, 0x01}})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0x00}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0xFF}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0xFF, 0x00, 0x00, 0xFF}})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0x00}})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0x00}})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0xFF, 0x00, 0xFF, 0xFF}})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0x00}})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0xFF, 0xFF, 0x00, 0xFF}})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0xFF, 0x00, 0xA5, 0xFF}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0xFF, 0xCC, 0x00, 0x59}})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0xFF, 0x80, 0x80, 0x80}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xFF, 0xC0, 0xC0, 0xC0}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0xFF, 0x40, 0x40, 0x40}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0xFF, 0x2C, 0x2C, 0x2C}})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0xFF, 0x63, 0x61, 0x24}})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0xFF, 0x81, 0x3E, 0x02}})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0xFF, 0xF7, 0x87, 0x41}})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0xFF, 0x2E, 0x3F, 0xEF}})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0xFF, 0x00, 0xB9, 0xFC}})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0xFF, 0x52, 0xA8, 0x2D}})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xFF, 0xFF, 0xFF, 0xE0}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xFF, 0xFF, 0xD5, 0xE6}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0xFF, 0x90, 0xEE, 0x90}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0xFF, 0xFF, 0xC8, 0x4F}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0xFF, 0xCD, 0x5A, 0x6A}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xFF, 0xC1, 0xB6, 0xFF}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0xFF, 0x4F, 0x4F, 0x2F}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0xFF, 0x00, 0xD7, 0xFF}})

#elif defined(MGUI_COLOR_FORMAT_ARGB4444)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.value = 0xF001})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.value = 0xF000})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.value = 0xFFFF})
    #define MGUI_COLOR_RED          ((mgui_color_t){.value = 0xFF00})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.value = 0xF0F0})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.value = 0xF00F})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.value = 0xFFF0})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.value = 0xF0FF})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.value = 0xFF0F})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.value = 0xFFA0})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.value = 0xF50C})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.value = 0xF888})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.value = 0xFCCC})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.value = 0xF444})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.value = 0xF222})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.value = 0xF266})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.value = 0xF038})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.value = 0xF48F})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.value = 0xFE32})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.value = 0xFFB0})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.value = 0xF2A5})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.value = 0xFEFF})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.value = 0xFEDF})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.value = 0xF9E9})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.value = 0xF4CF})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.value = 0xF65C})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.value = 0xFFBC})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.value = 0xF244})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.value = 0xFFD0})
    
#elif defined(MGUI_COLOR_FORMAT_ARGB1555)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.value = 0x8001})  // #010201
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.value = 0x8000})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.value = 0xFFFF})
    #define MGUI_COLOR_RED          ((mgui_color_t){.value = 0xFC00})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.value = 0x83E0})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.value = 0x801F})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.value = 0xFFE0})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.value = 0x83FF})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.value = 0xFC1F})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.value = 0xFE80})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.value = 0xAC19})  // #5900CC
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.value = 0xC210})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.value = 0xE318})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.value = 0xA108})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.value = 0x94A5})  // #2C2C2C
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.value = 0x918C})  // #246163
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.value = 0x80F0})  // #023E81
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.value = 0xA21E})  // #4187F7
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.value = 0xF4E5})  // #EF3F2E
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.value = 0xFEE0})  // #FCB900
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.value = 0x96AA})  // #2DA852
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.value = 0xF3FF})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.value = 0xF35F})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.value = 0xCBB2})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.value = 0xA73F})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.value = 0xB579})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.value = 0xFED8})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.value = 0x9529})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.value = 0xFF40})

#elif defined(MGUI_COLOR_FORMAT_L8)
    // Grayscale values (0=black, 255=white)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.ch = {0x02}})  // #010201 → L≈2
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.ch = {0x00}})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.ch = {0xFF}})
    #define MGUI_COLOR_RED          ((mgui_color_t){.ch = {0x4C}})  // ~30% luminance
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.ch = {0x96}})  // ~59% luminance
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.ch = {0x1D}})  // ~11% luminance
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.ch = {0xE2}})  // ~89% luminance
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.ch = {0xB3}})  // ~70% luminance
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.ch = {0x69}})  // ~41% luminance
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.ch = {0xA5}})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.ch = {0x32}})  // #5900CC → L≈50
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.ch = {0x80}})
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.ch = {0xC0}})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.ch = {0x40}})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.ch = {0x2C}})  // #2C2C2C → L≈44
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.ch = {0x54}})  // #246163 → L≈84
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.ch = {0x34}})  // #023E81 → L≈52
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.ch = {0x7F}})  // #4187F7 → L≈127
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.ch = {0x72}})  // #EF3F2E → L≈114
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.ch = {0xB8}})  // #FCB900 → L≈184
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.ch = {0x79}})  // #2DA852 → L≈121
    
    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.ch = {0xF0}})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.ch = {0xD9}})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.ch = {0xB8}})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.ch = {0x8F}})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.ch = {0x5E}})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.ch = {0xC9}})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.ch = {0x4F}})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.ch = {0xE1}})

#elif defined(MGUI_COLOR_FORMAT_I8) || defined(MGUI_COLOR_FORMAT_I4) || defined(MGUI_COLOR_FORMAT_I1)
    #define MGUI_COLOR_DEFAULT       ((mgui_color_t){.value = 0})   // #010201 → index 0
    #define MGUI_COLOR_BLACK        ((mgui_color_t){.value = 0})
    #define MGUI_COLOR_WHITE        ((mgui_color_t){.value = 15})
    #define MGUI_COLOR_RED          ((mgui_color_t){.value = 40})
    #define MGUI_COLOR_GREEN        ((mgui_color_t){.value = 48})
    #define MGUI_COLOR_BLUE         ((mgui_color_t){.value = 32})
    #define MGUI_COLOR_YELLOW       ((mgui_color_t){.value = 44})
    #define MGUI_COLOR_CYAN         ((mgui_color_t){.value = 52})
    #define MGUI_COLOR_MAGENTA      ((mgui_color_t){.value = 36})
    #define MGUI_COLOR_ORANGE       ((mgui_color_t){.value = 43})
    #define MGUI_COLOR_PURPLE       ((mgui_color_t){.value = 108})
    #define MGUI_COLOR_GRAY         ((mgui_color_t){.value = 10})  // Placeholder, adjust if needed
    #define MGUI_COLOR_LIGHT_GRAY   ((mgui_color_t){.value = 11})
    #define MGUI_COLOR_DARK_GRAY    ((mgui_color_t){.value = 12})
    #define MGUI_COLOR_GRAY_DEFAULT ((mgui_color_t){.value = 3})   // #2C2C2C → Placeholder, adjust for palette
    #define MGUI_COLOR_TEAL         ((mgui_color_t){.value = 60})   // #246163 → Placeholder, adjust for palette
    #define MGUI_COLOR_NAVY         ((mgui_color_t){.value = 25})   // #023E81 → Placeholder, adjust for palette
    #define MGUI_COLOR_AZURE        ((mgui_color_t){.value = 20})   // #4187F7 → Placeholder, adjust for palette
    #define MGUI_COLOR_CRIMSON      ((mgui_color_t){.value = 35})   // #EF3F2E → Placeholder, adjust for palette
    #define MGUI_COLOR_AMBER        ((mgui_color_t){.value = 45})   // #FCB900 → Placeholder, adjust for palette
    #define MGUI_COLOR_EMERALD      ((mgui_color_t){.value = 55})   // #2DA852 → Placeholder, adjust for palette

    #define MGUI_COLOR_ELEM_LIGHT_CYAN      ((mgui_color_t){.value = 30})
    #define MGUI_COLOR_ELEM_LIGHT_VIOLET    ((mgui_color_t){.value = 82})
    #define MGUI_COLOR_ELEM_BRIGHT_GREEN    ((mgui_color_t){.value = 71})
    #define MGUI_COLOR_ELEM_CYAN_BLUE       ((mgui_color_t){.value = 78})
    #define MGUI_COLOR_ELEM_BLUE_INDIGO     ((mgui_color_t){.value = 9})
    #define MGUI_COLOR_ELEM_LIGHT_PINK      ((mgui_color_t){.value = 88})
    #define MGUI_COLOR_ELEM_DARK_SLATE      ((mgui_color_t){.value = 244})
    #define MGUI_COLOR_ELEM_GOLD_YELLOW     ((mgui_color_t){.value = 43})
#endif

/**
 * @brief Generic structure to describe a single glyph.
 * Packed to save memory. Total size: 10 bytes
 */
typedef struct __attribute__((packed)) {
    uint8_t  width;      // Width of the glyph bitmap
    uint8_t  height;     // Height of the glyph bitmap
    uint8_t  advance_x;  // Horizontal distance to next char origin
    int8_t   bitmap_left;// Horizontal offset from origin to bitmap left
    int8_t   bitmap_top; // Vertical offset from origin to bitmap top
    uint32_t data_offset;// Byte offset into the main bitmap data array
} mgui_glyph_t;

/**
 * @brief Sparse glyph entry (codepoint + glyph data).
 * Used to store only glyphs that actually exist in the font.
 */
typedef struct {
    uint16_t codepoint;  // Unicode codepoint
    mgui_glyph_t glyph;   // Glyph data
} mgui_glyph_entry_t;

/**
 * @brief Generic main font structure with sparse glyph storage.
 */
typedef struct {
    const uint8_t* bitmap_data; 
    const mgui_glyph_entry_t* glyphs;  // Now points to sparse array
    uint16_t          num_glyphs;     // Number of valid glyphs in array
    uint16_t          first_char;     // Range hint (for validation)
    uint16_t          last_char;      // Range hint (for validation)
    uint8_t           bpp;         
    uint8_t           line_height; 
} mgui_font_t;

// #define KEYPAD_ENABLED  /**< Hardware-keypad navigation. Disable via -DMGUI_KEYPAD_DISABLE. */

/* Key codes used with mgui_input_device_key_down(). ASCII values are also accepted. */
#define MGUI_KEY_TAB         9
#define MGUI_KEY_ENTER       13
#define MGUI_KEY_LEFT        37   /**< Maps to VK_LEFT  on Windows. */
#define MGUI_KEY_UP          38   /**< Maps to VK_UP    on Windows. */
#define MGUI_KEY_RIGHT       39   /**< Maps to VK_RIGHT on Windows. */
#define MGUI_KEY_DOWN        40   /**< Maps to VK_DOWN  on Windows. */

#ifdef KEYPAD_ENABLED
#define KEYPAD_FOCUS_HIGHLIGHT        /**< Draw a focus ring on the highlighted widget. */
#define KEYPAD_FOCUS_COLOR MGUI_COLOR_PURPLE
#endif

/** Signature of the event callback registered with mgui_widget_click_handler(). */
typedef void (*mgui_event_callback_t)(mgui_widget_t* obj, mgui_event_t event);

/* MSVC does not recognise GCC's __attribute__ syntax — define it away. */
#ifdef _MSC_VER
    #define __attribute__(x)
#endif

/* ── Geometry structures ──────────────────────────────────────────────────── */

/** Axis-aligned rectangle, always relative to its parent widget. */
typedef struct __attribute__((packed)) {
    int16_t x;      /**< Left edge offset in pixels from parent origin. */
    int16_t y;      /**< Top  edge offset in pixels from parent origin. */
    int16_t width;  /**< Width  in pixels.                              */
    int16_t height; /**< Height in pixels.                              */
} mgui_area_t;

/** 2-D point in screen-space (or parent-relative) coordinates. */
typedef struct __attribute__((packed)) {
    int16_t x; /**< Horizontal position. */
    int16_t y; /**< Vertical   position. */
} mgui_point_t;

/* ── Font configuration ─────────────────────────────────────────────────────── */
/* Enable only the fonts the application actually uses to save flash.         */

#define DEFAULT_FONT_TEXT_ENABLE
#define MGUI_WIDGET_ENABLE_FONT_LEXEND_24PT_2BPP
#define MGUI_WIDGET_ENABLE_FONT_HINDI_14PT_2BPP

/** Numeric font identifier passed to mgui_widget_*_set_font_type() functions. */
typedef uint8_t mgui_builtin_font_t;

/** Default text-rendering scale factor (100 = 1×, 200 = 2×, etc.). */
#define GUI_DEFAULT_FONT_SCALE 100

enum {
    MGUI_FONT_DEFAULT = 0,              /**< Built-in compact bitmap fallback font. */
#ifdef MGUI_WIDGET_ENABLE_FONT_ROBOTO_24PT_2BPP
    MGUI_FONT_ROBOTO_24PT_2BPP,
#endif
#ifdef MGUI_WIDGET_ENABLE_FONT_ROBOTO_16PT_4BPP
    MGUI_FONT_ROBOTO_16PT_4BPP,
#endif
#ifdef MGUI_WIDGET_ENABLE_FONT_HINDI_14PT_2BPP
    MGUI_FONT_HINDI_14PT_2BPP,
#endif
#ifdef MGUI_WIDGET_ENABLE_FONT_LEXEND_24PT_2BPP
    MGUI_FONT_LEXEND_24PT_2BPP,
#endif
    MGUI_FONT_CUSTOM_PTR  /**< Font data supplied by a user-provided pointer. */
};

/* ── Image / compression types ────────────────────────────────────────────── */

/** Codec tag stored in each mgui_compressed_image_t descriptor. */
typedef enum {
    COMPRESSION_TYPE_NONE = 0,
    COMPRESSION_TYPE_RLE = 1,
    COMPRESSION_TYPE_LZSS = 2,
    COMPRESSION_TYPE_DPCM = 3,
    COMPRESSION_TYPE_INDEXED_2BIT = 4,
    COMPRESSION_TYPE_INDEXED_4BIT = 5,
    COMPRESSION_TYPE_INDEXED_8BIT = 6,
    COMPRESSION_TYPE_GRAYSCALE_2BIT = 7,
    COMPRESSION_TYPE_GRAYSCALE_4BIT = 8,
    COMPRESSION_TYPE_GRAYSCALE_8BIT = 9
} compression_type_t;

/** Descriptor for a compressed image asset.
 *  Typically auto-generated by the image-compressor tool and stored in flash. */
typedef struct {
    uint8_t compression_type;
    uint16_t width;
    uint16_t height;
    uint32_t compressed_size;
    const uint8_t* data;
    const uint16_t* palette;             // Can be uint16_t* or uint32_t* depending on format
    uint16_t palette_size;
    uint8_t bits_per_index;
} mgui_compressed_image_t;

/* ── Widget-specific auxiliary types ────────────────────────────────────────── */

/** Opaque radio-button group handle. Create one with mgui_widget_radio_group_create(). */
typedef struct _gui_radio_group mgui_radio_group_t;

/** Slider orientation. */#ifdef MGUI_WIDGET_ENABLE_SLIDER
typedef enum {
    MGUI_SLIDER_HORIZONTAL = 0,
    MGUI_SLIDER_VERTICAL = 1
} mgui_slider_orientation_t;
#endif

/** Progress-bar fill direction constant used with mgui_widget_progress_bar_set_orientation(). */
#ifdef MGUI_WIDGET_ENABLE_PROGRESS_BAR
typedef enum {
    MGUI_PROGRESS_BAR_HORIZONTAL = 0,
    MGUI_PROGRESS_BAR_VERTICAL = 1
} mgui_progress_bar_orientation_t;
#endif

#ifdef MGUI_WIDGET_ENABLE_BAR_CHART
typedef enum {
    BAR_CHART_VERTICAL   = 0, /**< Bars grow upward (Y-axis).      */
    BAR_CHART_HORIZONTAL = 1  /**< Bars grow rightward (X-axis).   */
} mgui_bar_chart_orientation_t;

/** Controls whether numeric values are rendered alongside each bar. */
typedef enum {
    BAR_CHART_VALUE_NONE      = 0, /**< No value annotation.                    */
    BAR_CHART_VALUE_ON_BAR    = 1, /**< Value drawn inside the bar.             */
    BAR_CHART_VALUE_ABOVE_BAR = 2, /**< Value drawn above / beside the bar.     */
    BAR_CHART_VALUE_TOOLTIP   = 3  /**< Value shown on touch / hover event.     */
} mgui_bar_chart_value_mode_t;
#endif

#ifdef MGUI_WIDGET_ENABLE_PIE_CHART
/** Visual rendering style for pie chart slices. */
typedef enum {
    PIE_CHART_STYLE_SOLID    = 0, /**< Uniform solid fill per slice.            */
    PIE_CHART_STYLE_GRADIENT = 1, /**< Gradient fill per slice.                 */
    PIE_CHART_STYLE_OUTLINED = 2, /**< Border only; slice interiors are empty.  */
    PIE_CHART_STYLE_3D       = 3  /**< Pseudo-3D shadow / depth effect.         */
} gui_pie_chart_style_t;

/** Controls where slice labels are drawn. */
typedef enum {
    PIE_CHART_LABEL_NONE    = 0, /**< No labels displayed.                     */
    PIE_CHART_LABEL_INSIDE  = 1, /**< Labels centred inside each slice.        */
    PIE_CHART_LABEL_OUTSIDE = 2, /**< Labels outside the chart with lead lines.*/
    PIE_CHART_LABEL_LEGEND  = 3  /**< Labels in a separate legend box.         */
} gui_pie_chart_label_mode_t;

/** Controls whether slice values are shown and in what format. */
typedef enum {
    PIE_CHART_VALUE_NONE       = 0, /**< No value annotation.                   */
    PIE_CHART_VALUE_PERCENTAGE = 1, /**< Percentage of total  (e.g. "25%").     */
    PIE_CHART_VALUE_ABSOLUTE   = 2, /**< Raw numeric value    (e.g. "250").     */
    PIE_CHART_VALUE_BOTH       = 3  /**< Both forms            (e.g. "250 (25%)"). */
} gui_pie_chart_value_mode_t;
#endif /* MGUI_WIDGET_ENABLE_PIE_CHART */

#endif /* _MGUI_COMMON_DEFS_H */