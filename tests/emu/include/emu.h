/*
 * Host emulator stubs: just enough of the Flipper SDK to compile the app's
 * drawing code on a PC. Canvas calls are rendered with the firmware's own
 * u8g2 library and fonts, so screenshots match the device pixel for pixel.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNUSED(x) (void)(x)
#define FURI_LOG_W(tag, ...) ((void)0)
#define FuriWaitForever 0xFFFFFFFFu
#define furi_ms_to_ticks(x) (x)

typedef enum { FuriStatusOk = 0, FuriStatusError = -1 } FuriStatus;
typedef struct FuriMutex FuriMutex;
typedef struct FuriMessageQueue FuriMessageQueue;
typedef struct FuriTimer FuriTimer;
typedef enum { FuriMutexTypeNormal } FuriMutexType;
typedef enum { FuriTimerTypePeriodic } FuriTimerType;
typedef void (*FuriTimerCallback)(void*);

extern uint32_t emu_tick;
uint32_t furi_get_tick(void);
FuriMutex* furi_mutex_alloc(FuriMutexType);
void furi_mutex_free(FuriMutex*);
FuriStatus furi_mutex_acquire(FuriMutex*, uint32_t);
FuriStatus furi_mutex_release(FuriMutex*);
FuriMessageQueue* furi_message_queue_alloc(uint32_t, uint32_t);
void furi_message_queue_free(FuriMessageQueue*);
FuriStatus furi_message_queue_put(FuriMessageQueue*, const void*, uint32_t);
FuriStatus furi_message_queue_get(FuriMessageQueue*, void*, uint32_t);
FuriTimer* furi_timer_alloc(FuriTimerCallback, FuriTimerType, void*);
void furi_timer_free(FuriTimer*);
FuriStatus furi_timer_start(FuriTimer*, uint32_t);
FuriStatus furi_timer_stop(FuriTimer*);
void* furi_record_open(const char*);
void furi_record_close(const char*);
void furi_delay_ms(uint32_t);
void furi_delay_us(uint32_t);

/* HAL */
typedef struct { void* port; uint16_t pin; } GpioPin;
typedef enum { GpioModeAnalog, GpioModeInterruptFall } GpioMode;
typedef enum { GpioPullUp } GpioPull;
typedef enum { GpioSpeedVeryHigh } GpioSpeed;
typedef void (*GpioExtiCallback)(void*);
extern const GpioPin gpio_ext_pa7;
void furi_hal_gpio_init(const GpioPin*, GpioMode, GpioPull, GpioSpeed);
void furi_hal_gpio_init_simple(const GpioPin*, GpioMode);
void furi_hal_gpio_add_int_callback(const GpioPin*, GpioExtiCallback, void*);
void furi_hal_gpio_remove_int_callback(const GpioPin*);
bool furi_hal_power_is_otg_enabled(void);
bool furi_hal_power_enable_otg(void);
void furi_hal_power_disable_otg(void);
void furi_hal_power_insomnia_enter(void);
void furi_hal_power_insomnia_exit(void);
bool furi_hal_speaker_acquire(uint32_t);
void furi_hal_speaker_start(float, float);
void furi_hal_speaker_stop(void);
void furi_hal_speaker_release(void);
uint32_t furi_hal_random_get(void);
typedef enum { FuriHalBusTIM2 } FuriHalBus;
bool furi_hal_bus_is_enabled(FuriHalBus);
void furi_hal_bus_enable(FuriHalBus);
void furi_hal_bus_disable(FuriHalBus);
typedef struct { volatile uint32_t CR1, PSC, ARR, EGR, CNT; } EmuTim;
typedef struct { volatile uint32_t APB1SMENR1; } EmuRcc;
extern EmuTim emu_tim2;
extern EmuRcc emu_rcc;
#define TIM2 (&emu_tim2)
#define RCC (&emu_rcc)
#define TIM_EGR_UG 1u
#define TIM_CR1_CEN 1u
#define RCC_APB1SMENR1_TIM2SMEN 1u

/* GUI */
#include "gui/canvas.h"
typedef struct ViewPort ViewPort;
typedef struct Gui Gui;
typedef enum { GuiLayerFullscreen } GuiLayer;
#define RECORD_GUI "gui"
typedef enum { InputKeyUp, InputKeyDown, InputKeyRight, InputKeyLeft, InputKeyOk, InputKeyBack } InputKey;
typedef enum { InputTypePress, InputTypeRelease, InputTypeShort, InputTypeLong, InputTypeRepeat } InputType;
typedef struct { uint32_t sequence; InputKey key; InputType type; } InputEvent;
typedef void (*ViewPortDrawCallback)(Canvas*, void*);
typedef void (*ViewPortInputCallback)(InputEvent*, void*);
ViewPort* view_port_alloc(void);
void view_port_free(ViewPort*);
void view_port_draw_callback_set(ViewPort*, ViewPortDrawCallback, void*);
void view_port_input_callback_set(ViewPort*, ViewPortInputCallback, void*);
void view_port_update(ViewPort*);
void gui_add_view_port(Gui*, ViewPort*, GuiLayer);
void gui_remove_view_port(Gui*, ViewPort*);

/* Notifications */
typedef struct { int type; } NotificationMessage;
typedef const NotificationMessage* NotificationSequence[];
typedef struct NotificationApp NotificationApp;
#define RECORD_NOTIFICATION "notification"
void notification_message(NotificationApp*, const NotificationSequence*);
extern const NotificationMessage message_vibro_on, message_vibro_off, message_delay_50,
    message_delay_100, message_delay_250;
extern const NotificationSequence sequence_blink_green_10, sequence_blink_yellow_10,
    sequence_blink_red_10, sequence_set_only_red_255, sequence_set_only_green_255,
    sequence_set_only_blue_255, sequence_reset_rgb, sequence_display_backlight_enforce_on,
    sequence_display_backlight_enforce_auto;

/* Storage */
typedef struct Storage Storage;
typedef struct File File;
#define RECORD_STORAGE "storage"
#define APP_DATA_PATH(p) "/data/" p
typedef enum { FSAM_READ = 1, FSAM_WRITE = 2 } FS_AccessMode;
typedef enum { FSOM_OPEN_EXISTING = 1, FSOM_CREATE_ALWAYS = 4 } FS_OpenMode;
File* storage_file_alloc(Storage*);
void storage_file_free(File*);
bool storage_file_open(File*, const char*, FS_AccessMode, FS_OpenMode);
bool storage_file_close(File*);
size_t storage_file_read(File*, void*, size_t);
size_t storage_file_write(File*, const void*, size_t);

/* Expansion */
typedef struct Expansion Expansion;
#define RECORD_EXPANSION "expansion"
void expansion_enable(Expansion*);
void expansion_disable(Expansion*);
