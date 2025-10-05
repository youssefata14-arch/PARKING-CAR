/*
 * ultrasonic.c
 *
 *  Created on: Oct 5, 2025
 *      Author: ata
 */
#include "ultrasonic.h"
#include "util/delay.h"

uint8 edgeCount = 0;
uint16 timePeriod = 0;
void Ultrasonic_init(void) {
	ICU_ConfigType configuration ={F_CPU_8,RAISING};
	ICU_init(&configuration);
	ICU_setCallBack(Ultrasonic_edgeProcessing);
	GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT , ULTRASONIC_TRIGGER_PIN , PIN_OUTPUT);
}

void Ultrasonic_Trigger(void){
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT, ULTRASONIC_TRIGGER_PIN, LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT, ULTRASONIC_TRIGGER_PIN, LOGIC_LOW);
}



uint16 Ultrasonic_readDistance(void){
	uint16 DISTANCE=0;
	Ultrasonic_Trigger();
	while(edgeCount != 2);
	DISTANCE=(uint16)(timePeriod/117.6)+1;
	edgeCount=0;
	return DISTANCE;
}


void Ultrasonic_edgeProcessing(void){
	edgeCount++;
	if(edgeCount == 1)
	{
		/*
		 * Clear the timer counter register to start measurements from the
		 * first detected rising edge
		 */
		ICU_clearTimerValue();
		/* Detect falling edge */
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(edgeCount == 2)
	{
		/* Store the High time value */
		timePeriod = ICU_getInputCaptureValue();
		/* Detect rising edge */
		ICU_setEdgeDetectionType(RAISING);
	}
}








