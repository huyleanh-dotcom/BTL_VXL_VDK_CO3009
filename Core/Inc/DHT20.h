/*
 * DHT20.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"

#define DHT20_I2C_ADDR (0x38 << 1)

void dht20_init(void);
void dht20_read_task(void);

#endif /* INC_DHT20_H_ */
