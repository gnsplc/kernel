#include "kernel.hpp"
#include "hal.hpp"

void init() {
    hal::console_init();
    hal::console_write("Hello World!\n");
}

void loop() {
    // PLC scan cycle goes here.
}
