#include "DrvTLE75620.h"

static TLE75620_InterfaceType s_interface;
static uint8_t s_output_shadow;
static uint8_t s_initialized;

DrvTLE75620_StatusType TLE75620_Init(const TLE75620_InterfaceType *interface)
{
    if ((interface == 0) || (interface->write_output_register == 0))
    {
        return DRV_TLE75620_INVALID_PARAM;
    }

    s_interface = *interface;
    s_output_shadow = 0U;
    s_initialized = 1U;

    /* Demo behavior: initialize the output register to all OFF. */
    if (s_interface.write_output_register(s_output_shadow) != DRV_TLE75620_OK)
    {
        s_initialized = 0U;
        return DRV_TLE75620_TRANSPORT_ERROR;
    }

    return DRV_TLE75620_OK;
}

DrvTLE75620_StatusType TLE75620_SetOutput(uint8_t output_mask, TLE75620_OutputStateType state)
{
    uint8_t new_output_value;

    if (s_initialized == 0U)
    {
        return DRV_TLE75620_NOT_INITIALIZED;
    }

    if ((output_mask == 0U) ||
        ((output_mask & (uint8_t)(~TLE75620_OUT_VALID_MASK)) != 0U) ||
        ((state != TLE75620_OUTPUT_ENABLE) && (state != TLE75620_OUTPUT_DISABLE)))
    {
        return DRV_TLE75620_INVALID_PARAM;
    }

    if (state == TLE75620_OUTPUT_ENABLE)
    {
        new_output_value = (uint8_t)(s_output_shadow | output_mask);
    }
    else
    {
        new_output_value = (uint8_t)(s_output_shadow & (uint8_t)(~output_mask));
    }

    if (s_interface.write_output_register(new_output_value) != DRV_TLE75620_OK)
    {
        return DRV_TLE75620_TRANSPORT_ERROR;
    }

    s_output_shadow = new_output_value;
    return DRV_TLE75620_OK;
}

DrvTLE75620_StatusType TLE75620_GetOutputShadow(uint8_t *output_value)
{
    if ((s_initialized == 0U) || (output_value == 0))
    {
        return DRV_TLE75620_INVALID_PARAM;
    }

    *output_value = s_output_shadow;
    return DRV_TLE75620_OK;
}
