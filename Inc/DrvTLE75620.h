#ifndef DRV_TLE75620_H
#define DRV_TLE75620_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    DRV_TLE75620_OK = 0,
    DRV_TLE75620_INVALID_PARAM,
    DRV_TLE75620_NOT_INITIALIZED,
    DRV_TLE75620_TRANSPORT_ERROR
} DrvTLE75620_StatusType;

typedef enum
{
    TLE75620_OUTPUT_DISABLE = 0,
    TLE75620_OUTPUT_ENABLE
} TLE75620_OutputStateType;

/* Provisional example mapping; verify against the exact datasheet. */
typedef enum
{
    TLE75620_OUT_TSL_FR  = 0x80U,
    TLE75620_OUT_TSL_FL  = 0x40U,
    TLE75620_OUT_TSL_RR  = 0x20U,
    TLE75620_OUT_TSL_RL  = 0x10U,
    TLE75620_OUT_LICENSE = 0x08U,
    TLE75620_OUT_TAIL    = 0x04U,
    TLE75620_OUT_STOP    = 0x02U
} TLE75620_OutputChannelType;

#define TLE75620_OUT_VALID_MASK (0xFEU)

typedef DrvTLE75620_StatusType (*TLE75620_WriteOutputCallbackType)(uint8_t output_value);

typedef struct
{
    TLE75620_WriteOutputCallbackType write_output_register;
} TLE75620_InterfaceType;

DrvTLE75620_StatusType TLE75620_Init(const TLE75620_InterfaceType *interface);
DrvTLE75620_StatusType TLE75620_SetOutput(uint8_t output_mask, TLE75620_OutputStateType state);
DrvTLE75620_StatusType TLE75620_GetOutputShadow(uint8_t *output_value);

#ifdef __cplusplus
}
#endif

#endif /* DRV_TLE75620_H */
