#/*
 * mGui- mgui_hal.h
 * Copyright (c) 2026 mGui.dev
 * Licensed under the MIT License.
 * See LICENSE file for details.
 */

/**
 * @file    mgui_hal.h
 * @brief   Hardware Abstraction Layer interface for the mGui library.
 *
 * Provides the platform-specific hooks that the GUI engine calls to:
 *   - write individual pixels or flush a rendered buffer to the display,
 *   - emit debug text on MCU targets.
 *
 * Implementors must supply definitions for every function declared here.
 * Desktop (Windows / Linux) builds may use the provided reference
 * implementations in platform/windows/ and platform/linux/.
 * */

#ifndef MGUI_HAL_H
#define MGUI_HAL_H

#include <stdint.h>
#include "mgui_interface.h"

/* ── Screen geometry ──────────────────────────────────────────────────────── */

/** Logical display dimensions used in application code.
 *  These values are passed to mgui_init() at startup.  The library internals
 *  read the runtime values — changing these here takes effect automatically
 *  without rebuilding the .a library. */
#define SCREEN_WIDTH        800     /**< Physical display width  in pixels. */
#define SCREEN_HEIGHT       600     /**< Physical display height in pixels. */

/* ── Rendering buffer ─────────────────────────────────────────────────────── */

/** Render-buffer size in KB. This will be malloc once at runtime. */
#define MGUI_BUFFER_SIZE_KB 30

/* ── Platform selection ───────────────────────────────────────────────────── */

//#define PLATFORM_MCU    /**< Uncomment when building for an MCU target. */

/* ── Debug output ─────────────────────────────────────────────────────────── */

/** NOTE: DEBUG_EN and DEBUG_LEVEL are baked into the pre-built .a at library
 *  compile time.  Changing them here has no effect when linking against a
 *  pre-built .a.  To change debug verbosity, rebuild the library from source. */
//#define DEBUG_EN                    /**< Enable the debug-print subsystem.     */
//#define DEBUG_LEVEL 2               /**< Verbosity: 0=off 1=error 2=warn 3=debug 4=info */

/* ── Initialisation & teardown ────────────────────────────────────────────── */

/**
 * Initialises the display hardware and any platform resources.
 * Must be called once before mgui_init().
 * @param data  Platform-specific initialisation data (may be NULL).
 */
void gui_hal_init(void* data);

/**
 * Releases all platform resources acquired by gui_hal_init().
 * Call this on application shutdown.
 */
void gui_hal_deinit(void);

/* ── Pixel & buffer routines ──────────────────────────────────────────────── */

/**
 * Writes a single pixel directly to the display.
 * @param x      Horizontal coordinate (0 = left edge).
 * @param y      Vertical coordinate   (0 = top edge).
 * @param color  Pixel colour in the active MGUI_COLOR_FORMAT.
 */
void gui_draw_pixel_hal(int16_t x, int16_t y, mgui_color_t color);

/**
 * Transfers a rendered pixel buffer to the display.
 * The buffer contains (width × height) pixels in the active MGUI_COLOR_FORMAT,
 * stored in row-major order.
 * @param buffer  Pointer to the source pixel data.
 * @param size    Total number of pixels in the buffer.
 * @param x       X coordinate of the top-left corner of the destination region.
 * @param y       Y coordinate of the top-left corner of the destination region.
 * @param width   Width  of the destination region in pixels.
 * @param height  Height of the destination region in pixels.
 */
void gui_hal_flush_buffer(mgui_color_t* buffer, uint32_t size,
                          int16_t x, int16_t y,
                          int16_t width, int16_t height);

/**
 * Signals the HAL that the full frame has been composed and may be presented
 * (e.g. DMA transfer complete, double-buffer swap, SDL_RenderPresent).
 */
void gui_hal_flush(void);

/* ── Debug output (MCU targets only) ─────────────────────────────────────── */

#if defined(PLATFORM_MCU)
/**
 * Outputs a null-terminated string to the platform debug channel.
 * On RP2040 this is typically a CDC-USB ring-buffer; see the example
 * implementation in the comment block at the bottom of this file (§1.1).
 * @param str  Null-terminated string to emit.
 */
void gui_hal_debug_print(const char* str);
#endif

#endif /* MGUI_HAL_H */