#include "mock_transport.h"

static uint8_t s_mock_output_register;

DrvTLE75620_StatusType MockTransport_WriteOutput(uint8_t output_value)
{
    s_mock_output_register = output_value;
    return DRV_TLE75620_OK;
}

uint8_t MockTransport_GetOutputValue(void)
{
    return s_mock_output_register;
}
