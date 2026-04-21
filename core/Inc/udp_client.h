/*
 * udp_client.h
 *
 *  Created on: Sep 5, 2025
 *      Author: Prateek
 */

#ifndef UDP_CLIENT_H
#define UDP_CLIENT_H

#include "lwip/udp.h"
#include "lwip/ip_addr.h"

#define SERVER_IP1 192
#define SERVER_IP2 168
#define SERVER_IP3 1
#define SERVER_IP4 10
#define SERVER_PORT 5005

void udp_client_init(void);
void udp_client_send_data(float x, float y, float z);
void udp_client_process(void); // Call in main loop

#endif
