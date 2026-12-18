#include <assert.h>
#include <stdio.h>
#include "DrvTLE75620.h"
#include "mock_transport.h"

int main(void)
{
    TLE75620_InterfaceType interface;
    uint8_t output_value = 0U;

    interface.write_output_register = MockTransport_WriteOutput;

    assert(TLE75620_SetOutput((uint8_t)TLE75620_OUT_TSL_FR,
                              TLE75620_OUTPUT_ENABLE) == DRV_TLE75620_NOT_INITIALIZED);

    assert(TLE75620_Init(&interface) == DRV_TLE75620_OK);
    assert(MockTransport_GetOutputValue() == 0x00U);

    assert(TLE75620_SetOutput((uint8_t)TLE75620_OUT_TSL_FR,
                              TLE75620_OUTPUT_ENABLE) == DRV_TLE75620_OK);
    assert(MockTransport_GetOutputValue() == 0x80U);

    /* Enable another channel: the first channel must remain enabled. */
    assert(TLE75620_SetOutput((uint8_t)TLE75620_OUT_TSL_FL,
                              TLE75620_OUTPUT_ENABLE) == DRV_TLE75620_OK);
    assert(MockTransport_GetOutputValue() == 0xC0U);

    /* Disable only TSL_FR: TSL_FL must remain enabled. */
    assert(TLE75620_SetOutput((uint8_t)TLE75620_OUT_TSL_FR,
                              TLE75620_OUTPUT_DISABLE) == DRV_TLE75620_OK);
    assert(MockTransport_GetOutputValue() == 0x40U);

    assert(TLE75620_GetOutputShadow(&output_value) == DRV_TLE75620_OK);
    assert(output_value == 0x40U);

    /* Disable all seven declared channels. */
    assert(TLE75620_SetOutput(TLE75620_OUT_VALID_MASK,
                              TLE75620_OUTPUT_DISABLE) == DRV_TLE75620_OK);
    assert(MockTransport_GetOutputValue() == 0x00U);

    assert(TLE75620_SetOutput(0x01U, TLE75620_OUTPUT_ENABLE) == DRV_TLE75620_INVALID_PARAM);

    puts("All TLE75620 host-demo tests passed.");
    return 0;
}
