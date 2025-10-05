/*
 * parkingcar.c
 *
 *  Created on: Oct 5, 2025
 *      Author: ata
 */

#include <util/delay.h>
#include "common_macros.h"
#include "lcd.h"
#include "buzzer.h"
#include "led.h"
#include "ultrasonic.h"
#include "avr/io.h"
#include <avr/interrupt.h>
#include "std_types.h"

uint16 distance;

int main(void){
	SET_BIT(SREG,7);
	LCD_init();
	BUZZER_init();
	LEDS_init();
	Ultrasonic_init();
	LCD_displayStringRowColumn(0,0,"Distance=    cm");
	while(1){
		distance=Ultrasonic_readDistance();
		LCD_moveCursor(0,10);
		LCD_intgerToString(distance);
		if(distance>20){
			BUZZER_off();
			LED_off(LED_RED_PORT_ID , LED_RED_PIN_ID );
			LED_off(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
			LED_off(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);
		}
		else if ((distance >= 16) && (distance <= 20)) {
			BUZZER_off();
			LED_on(LED_RED_PORT_ID , LED_RED_PIN_ID );
			LED_off(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
			LED_off(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);
		} else if ((distance >= 11) && (distance <= 16)) {
			BUZZER_off();
			LED_on(LED_RED_PORT_ID , LED_RED_PIN_ID );
			LED_on(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
			LED_off(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);

		} else if ((distance >= 6) && (distance <= 10)) {
			LCD_displayCharacter(' ');
			BUZZER_off();
			LED_on(LED_RED_PORT_ID , LED_RED_PIN_ID );
			LED_on(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
			LED_on(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);
		} else if (distance <= 5) {
			BUZZER_on();
			LCD_displayStringRowColumn(1,5,"STOP!!");
			while (distance <= 5) {
				distance=Ultrasonic_readDistance();
				LCD_moveCursor(0,10);
				LCD_intgerToString(distance);
				LED_on(LED_RED_PORT_ID , LED_RED_PIN_ID );
				LED_on(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
				LED_on(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);
				_delay_ms(200);
				LED_off(LED_RED_PORT_ID , LED_RED_PIN_ID );
				LED_off(LED_GREEN_PORT_ID,LED_GREEN_PIN_ID);
				LED_off(LED_BLUE_PORT_ID,LED_BLUE_PIN_ID);
				_delay_ms(200);
			}
			LCD_clearScreen();
			LCD_displayStringRowColumn(0, 0, "Distance=    cm");
			distance = Ultrasonic_readDistance();
			LCD_moveCursor(0, 10);
			LCD_intgerToString(distance);
			BUZZER_off();
		}
	}
}

