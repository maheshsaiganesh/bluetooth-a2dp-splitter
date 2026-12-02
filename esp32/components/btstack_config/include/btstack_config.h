// BTstack configuration for bluetooth-a2dp-splitter on the ESP32 (Classic / A2DP only).
// Based on BTstack's port/esp32 default config, minus LE, mesh and HFP.
#ifndef BTSTACK_CONFIG_H
#define BTSTACK_CONFIG_H

// Port related features
#define HAVE_ASSERT
#define HAVE_BTSTACK_STDIN
#define HAVE_EMBEDDED_TIME_MS
#define HAVE_FREERTOS_INCLUDE_PREFIX
#define HAVE_FREERTOS_TASK_NOTIFICATIONS
#define HAVE_HAL_UART_BUFFERS
#define HAVE_MALLOC

// Required by the ESP32 VHCI transport
#define ENABLE_HCI_CONTROLLER_TO_HOST_FLOW_CONTROL

#define ENABLE_LOG_ERROR
#define ENABLE_LOG_INFO // printed only while the HCI log (serial h) is on
#define ENABLE_PRINTF_HEXDUMP

#define ENABLE_CLASSIC
#define NVM_NUM_LINK_KEYS 16

// Buffers
#define HCI_OUTGOING_PRE_BUFFER_SIZE 4
#define HCI_ACL_PAYLOAD_SIZE (1691 + 4)
#define HCI_HOST_ACL_PACKET_LEN 1024
#define HCI_HOST_ACL_PACKET_NUM 10 // ~10 KB static; 20 left too little heap
#define HCI_HOST_SCO_PACKET_LEN 60
#define HCI_HOST_SCO_PACKET_NUM 0

#include "sdkconfig.h"

#endif
