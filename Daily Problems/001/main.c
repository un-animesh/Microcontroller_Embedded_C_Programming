/*
 * main.c
 *
 *  Created on: 12-Nov-2026
 *      Author: animesh
 */


#include<stdio.h>
#include<stdint.h>

char on []="On";
char off []="Off";


//#define motor_def "Motor"
//#define pump_def "Pump"
//#define cFan_def "Cooling Fan"
//#define heater_def "Heater"
//#define alarm_def "Alarm"
//#define sensor_def "Sensor"


typedef struct{
 uint8_t motor    	:	1;
 uint8_t pump     	:   1;
 uint8_t cFan      	:   1;
 uint8_t heater   	:   1;
 uint8_t alarm    	:   1;
 uint8_t sensor    	:   1;
 uint8_t comm    	:   1;
 uint8_t sysFault   :	1;
}HARDW_COMP_t;

//Pre processor Directives
void displayStatus(HARDW_COMP_t fData);
void checkBits(uint8_t iData);
void setBits(uint8_t *iData);
void clearBits(uint8_t *iData);
void toggleBits(uint8_t *iData);


int main(){

	uint8_t iData;
	HARDW_COMP_t fData;

	printf("Enter the HARDWARE COMPONENTS of 8 bit only: \n");
	if(scanf("%hhx",&iData) == 1)
	{
	fData.motor		= ((iData) & 0x1);
	fData.pump 		= (((iData) >> 1) & 0x1);
	fData.cFan 		= (((iData) >> 2) & 0x1);
	fData.heater 	= (((iData) >> 3) & 0x1);
	fData.alarm 	= (((iData) >> 4) & 0x1);
	fData.sensor 	= (((iData) >> 5) & 0x1);
	fData.comm 		= (((iData) >> 6) & 0x1);
	fData.sysFault 	= (((iData) >> 7) & 0x1);
	}else{
		printf("Invalid Input!!!\n");
		return 0;
	}


	while(1){
		uint8_t userInput;

		printf("Enter 0 to Exit\n");
		printf("Enter 1 to Display Status\n");
		printf("Enter 2 to Check Bits\n");
		printf("Enter 3 to Set Bits\n");
		printf("Enter 4 to Clear Bits\n");
		printf("Enter 5 to Toggle Bits\n");

		scanf("%hhu",&userInput);

		switch(userInput)
			{
			case 0:
				printf("**************************\n");
				printf("Exiting this application");
				return 0;

			case 1:
				printf("**************************\n");
				printf("Displaying the status of Components:\n");
				displayStatus( fData);
				printf("**************************\n");
				break;

			case 2:
				printf("**************************\n");
				printf("Displaying the Bits");
				checkBits (iData);
				printf("**************************\n");
				break;

			case 3:
				printf("**************************\n");
				printf("Setting Bits\n");
				setBits(&iData);
				fData.motor		= ((iData) & 0x1);
				fData.pump 		= (((iData) >> 1) & 0x1);
				fData.cFan 		= (((iData) >> 2) & 0x1);
				fData.heater 	= (((iData) >> 3) & 0x1);
				fData.alarm 	= (((iData) >> 4) & 0x1);
				fData.sensor 	= (((iData) >> 5) & 0x1);
				fData.comm 		= (((iData) >> 6) & 0x1);
				fData.sysFault 	= (((iData) >> 7) & 0x1);
				printf("**************************\n");
				break;

			case 4:
				printf("**************************\n");
				printf("Clear Bits\n");
				clearBits(&iData);
				fData.motor		= ((iData) & 0x1);
				fData.pump 		= (((iData) >> 1) & 0x1);
				fData.cFan 		= (((iData) >> 2) & 0x1);
				fData.heater 	= (((iData) >> 3) & 0x1);
				fData.alarm 	= (((iData) >> 4) & 0x1);
				fData.sensor 	= (((iData) >> 5) & 0x1);
				fData.comm 		= (((iData) >> 6) & 0x1);
				fData.sysFault 	= (((iData) >> 7) & 0x1);
				printf("**************************\n");
				break;

			case 5:
				printf("**************************\n");
				printf("Toggling Bits Program\n");

				toggleBits(&iData);
				fData.motor		= ((iData) & 0x1);
				fData.pump 		= (((iData) >> 1) & 0x1);
				fData.cFan 		= (((iData) >> 2) & 0x1);
				fData.heater 	= (((iData) >> 3) & 0x1);
				fData.alarm 	= (((iData) >> 4) & 0x1);
				fData.sensor 	= (((iData) >> 5) & 0x1);
				fData.comm 		= (((iData) >> 6) & 0x1);
				fData.sysFault 	= (((iData) >> 7) & 0x1);
				printf("**************************\n");
				break;

			default:
				printf("Invalid Input!\n");
			}
	}
	return 0;
}

void displayStatus(HARDW_COMP_t fData)
{
	printf("Motor is %s\n",fData.motor == 0 ? off : on);
	printf("Pump is %s\n",fData.pump == 0 ? off : on);
	printf("Cooling Fan is %s\n",fData.cFan == 0 ? off : on);
	printf("Heater is %s\n",fData.heater == 0 ? off : on);
	printf("Alarm is %s\n",fData.alarm == 0 ? off : on);
	printf("Sensor is %s\n",fData.sensor == 0 ? off : on);
	printf("Communication is %s\n",fData.comm == 0 ? off : on);
	printf("System Fault is %s\n",fData.sysFault == 0 ? off : on);
}

void checkBits(uint8_t iData)
{
	int32_t bitsPosition;
	printf("Enter b/w 0-7 to check bits\n");

	if (scanf("%d",&bitsPosition) == 1 && bitsPosition <= 7 && bitsPosition >=0)
	{

	uint8_t temp =iData & (1U << bitsPosition);

	printf("The %d bits is %s\n", bitsPosition, temp == 0? off : on);

	}else{
		printf("Invalid Input!!!\n");
	}
}

void setBits(uint8_t *iData)
{
	int32_t bitsPostion;
	printf("Enter the bit position to turn on hardware\n");

	if (scanf("%d",&bitsPostion) == 1 && bitsPostion >= 0 && bitsPostion <= 7)
	{
		*iData |= (1U << bitsPostion);



		uint8_t temp = *iData & (1U << bitsPostion);
		printf("%d bit position is %s\n", bitsPostion, temp == 0 ? off : on );
	}else{
		printf("Invalid Input!!!\n");
	}

}

void clearBits(uint8_t *iData)
{
	int32_t bitsPosition;
	printf("Enter the Bits to clear:\n ");

	if (scanf("%d",&bitsPosition) == 1 && bitsPosition <= 7 && bitsPosition >=0){
		*iData &= ~(1 << bitsPosition);
		printf("%d bit position clear successfully\n",bitsPosition);
	}else{
		printf("Invalid Input!!!\n");
	}
}
void toggleBits(uint8_t *iData)
{
	int32_t bitsPosition;
	printf("Enter the bits position to toggle:\n");
	if(scanf("%d",&bitsPosition) == 1 && bitsPosition <= 7 && bitsPosition >=0)
	{
	*iData ^= (1 << bitsPosition);
	}else{
		printf("Invalid Input!!!\n");
	}
}






