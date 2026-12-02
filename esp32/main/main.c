// ESP32 entry point: start BTstack on the internal controller, then the splitter.
#include "btstack_port_esp32.h"
#include "btstack_run_loop.h"
#include "btstack_stdio_esp32.h"
#include "esp_bt.h"

void hub_main(void);

void app_main(void) {
    // Classic only: hand the controller's LE memory back to the heap.
    esp_bt_controller_mem_release(ESP_BT_MODE_BLE);
    btstack_init();
    btstack_stdio_init();
    hub_main();
    btstack_run_loop_execute();
}
