#include "udp_client.h"
#include "lwip/err.h"
#include "lwip/pbuf.h"
#include <stdio.h>

static struct udp_pcb *udp_client_pcb = NULL;
static ip_addr_t server_ip;

void udp_client_init(void)
{
    // Set server IP
    IP4_ADDR(&server_ip, SERVER_IP1, SERVER_IP2, SERVER_IP3, SERVER_IP4);

    // Create UDP PCB
    udp_client_pcb = udp_new();
    if (!udp_client_pcb) {
        printf("UDP: Failed to create PCB!\r\n");
        return;
    }

    printf("UDP: PCB created, ready to send data\r\n");
}

void udp_client_send_data(float x, float y, float z)
{
    if (!udp_client_pcb)
        return;

    char buffer[64];
    int len = snprintf(buffer, sizeof(buffer), "ADL345 Data X=%.2f,Y=%.2f,Z=%.2f\r\n", x, y, z);
    if (len <= 0)
        return;

    // Allocate pbuf
    struct pbuf *p = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);
    if (!p)
        return;

    memcpy(p->payload, buffer, len);

    // Send UDP packet
    err_t err = udp_sendto(udp_client_pcb, p, &server_ip, SERVER_PORT);
    if (err != ERR_OK) {
        printf("UDP: send error %d\r\n", err);
    }

    pbuf_free(p);
}

// Optional: Call in main loop to handle periodic tasks if needed
void udp_client_process(void)
{
    // For non-RTOS, lwIP tasks are processed in main loop
    // MX_LWIP_Process(); should already be called in main
}
