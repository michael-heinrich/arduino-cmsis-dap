/* CMSIS-DAP Interface Firmware
 * Copyright (c) 2009-2013 ARM Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
//#include <RTL.h>
#include <stdint.h>
#include <string.h>

//#include "rl_usb.h"
// #include "version.h"
#include "DAP_config.h"
#include "uart.h"
#include "DAP.h"

// Retrieve the in-memory SWD trace.  Each entry is request, ACK, and the
// little-endian data word observed or written during that transfer.
uint32_t DAP_ProcessVendorCommand(uint8_t *request, uint8_t *response) {
    if (*request == ID_DAP_Vendor0) {
        *response++ = ID_DAP_Vendor0;
        return SWD_TraceRead(response) + 1;
    }

    if (*request == ID_DAP_Vendor1) {
        SWD_TraceClear();
        *response = ID_DAP_Vendor1;
        return 1;
    }

#if defined(ARDUINO_TEENSY40)
    if (*request == ID_DAP_Vendor2) {
        const uint16_t widthUs = request[1] | (request[2] << 8);
        response[0] = ID_DAP_Vendor2;
        response[1] = DAP_OK;
        if (widthUs == 0) {
            digitalWrite(2, LOW);
            pinMode(2, OUTPUT);  // Return the pin from FlexPWM to GPIO.
        } else if (widthUs >= 900 && widthUs <= 2100) {
            // Convert high time in a 20 ms period to rounded 16-bit duty.
            analogWrite(2, (widthUs * 65536UL + 10000) / 20000);
        } else {
            response[1] = DAP_ERROR;
        }
        return 2;
    }
#endif

    *response = ID_DAP_Invalid;
    return 1;
}
