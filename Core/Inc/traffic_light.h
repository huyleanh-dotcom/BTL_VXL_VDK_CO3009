/*
 * traffic_light.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_
#include "global.h"


void turnOffAllLEDs(void);
void setTrafficRed1(void);
void setTrafficYellow1(void);
void setTrafficGreen1(void);
void setTrafficRed2(void);
void setTrafficYellow2(void);
void setTrafficGreen2(void);

void toggleRedLEDs(void);
void toggleYellowLEDs(void);
void toggleGreenLEDs(void);



#endif /* INC_TRAFFIC_LIGHT_H_ */
