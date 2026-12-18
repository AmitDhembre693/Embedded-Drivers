/**
 * @file        ECAL_SPI.h
 * @brief       Minimal ECAL SPI interface used by the TLE75620 demo.
 * @note        Replace the mock implementation with the target MCU SPI driver.
 */
#ifndef ECAL_SPI_H
#define ECAL_SPI_H

#include <stdint.h>

typedef enum
{
    ECAL_SPI_OK = 0U,
    ECAL_SPI_ERROR,
    ECAL_SPI_TIMEOUT,
    ECAL_SPI_INVALID_PARAM,
    ECAL_SPI_NOT_INITIALIZED
} ECAL_SPI_StatusType;

ECAL_SPI_StatusType ECAL_SPI_Init(void);
ECAL_SPI_StatusType ECAL_SPI_TransmitReceive16(uint16_t u16TxData, uint16_t *pu16RxData);

#endif /* ECAL_SPI_H */
