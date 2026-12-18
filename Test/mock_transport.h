#ifndef MOCK_TRANSPORT_H
#define MOCK_TRANSPORT_H

#include <stdint.h>
#include "DrvTLE75620.h"

DrvTLE75620_StatusType MockTransport_WriteOutput(uint8_t output_value);
uint8_t MockTransport_GetOutputValue(void);

#endif /* MOCK_TRANSPORT_H */
