/*
 * button.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_
#include "main.h"

void button_init(void) ;
void button_reading(void);
unsigned char is_button_pressed(unsigned char index);
unsigned char is_button_pressed_1s(unsigned char index);


#endif /* INC_BUTTON_H_ */
