
#include "TonyS_S3.h"
#include "TonySpace_LCDDisplay.h"
#include "TonySpace_TactSwitch.h"

#include <stdlib.h>
#include <stdio.h>

#include <Ticker.h>
#define LVGL_TICK_PERIOD 5
#define LVGL_TASK_PRIORITY 20
Ticker tickLVGL;


TonySpace_LCDST7789 *lcd_;
uint8_t lcdRot_;

TonySpace_LCDDisplay Tony_Display;


static uint16_t *draw_buf;
lv_display_t * disp;

void my_disp_flush( lv_display_t *disp, const lv_area_t *area, uint8_t * px_map);
void my_touchpad_read( lv_indev_t * indev, lv_indev_data_t * data );
static uint32_t my_tick(void);
static void lv_tick_handler(void);

TaskHandle_t LVGL_Task;
void lvgl_Task_CODE( void * pvParameters );

#if LV_USE_LOG != 0
void my_print( lv_log_level_t level, const char * buf )
{
    LV_UNUSED(level);
    Serial.println(buf);
    Serial.flush();
}
#endif


TonySpace_LCDDisplay::TonySpace_LCDDisplay()
{
	
}
void TonySpace_LCDDisplay::begin(uint8_t slot,uint8_t tfttype,uint8_t rotation)
{
	lcd.begin(slot,tfttype);
	lcd_ = &lcd;
	lcdRot_ = rotation;
	lcd.rotation(rotation);
	lcd.fillRec(0,0,lcd.width(),lcd.height(),TFT_BLACK);
	//delay(5000);
	lvglInit();
	
}

void TonySpace_LCDDisplay::lvglInit()
{
	Serial.println("LVGL Init...");
	lv_init();
	size_t dispBufSize = (lcd_->width() * lcd_->height() / 10 * (LV_COLOR_DEPTH / 8));
	if(psramFound())
	{
		Serial.println("init DisplayBuff = PS_RAM");
		draw_buf = (uint16_t*)ps_calloc(dispBufSize,sizeof(uint16_t)); 
	}	
	else
	{
		Serial.println("init DisplayBuff = RAM");
		draw_buf = (uint16_t*)calloc(dispBufSize,sizeof(uint16_t)); 
	}	
	lv_tick_set_cb(my_tick);

	#if LV_USE_LOG != 0
		Serial.println("Enable Log");
		lv_log_register_print_cb( my_print );
	#endif
	
	disp = lv_display_create(lcd_->width(), lcd_->height());
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, draw_buf, NULL, sizeof(uint16_t)*dispBufSize, LV_DISPLAY_RENDER_MODE_PARTIAL);	
	
	lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER); /*Touchpad should have POINTER type*/
    lv_indev_set_read_cb(indev, my_touchpad_read);
	
	//tickLVGL.attach_ms(LVGL_TICK_PERIOD, lv_tick_handler);
	
	xTaskCreatePinnedToCore(lvgl_Task_CODE, "Task1",10000,  NULL,LVGL_TASK_PRIORITY,&LVGL_Task,1);
	
}
static uint32_t my_tick(void)
{
    return millis();
}
static void lv_tick_handler(void)
{
  lv_tick_inc(LVGL_TICK_PERIOD);
}
void my_disp_flush( lv_display_t *disp, const lv_area_t *area, uint8_t * px_map)
{
	
		uint16_t * buf16 = (uint16_t *)px_map;
		lcd_->writeBuf(area->x1, area->y1,area->x2 - area->x1 + 1,area->y2 - area->y1 + 1, buf16);
		lv_display_flush_ready(disp);
			
}

void my_touchpad_read( lv_indev_t * indev, lv_indev_data_t * data )
{
	
}

void lvgl_Task_CODE( void * pvParameters )
{
  for(;;)
  {
	  uint32_t ms = lv_timer_handler();
	  vTaskDelay(pdMS_TO_TICKS(ms)) ;
  } 
}

