/**
 * @file        ECAL_SPI_Mock.c
 * @brief       Dummy ECAL SPI implementation for host compilation.
 * @author      Amit D
 *
 * @warning     This mock always returns ECAL_SPI_OK and a zero RX frame.
 *              It does not communicate with physical hardware and does
 *              not validate the TLE75620 SPI protocol.
 */
#include "ECAL_SPI.h"

ECAL_SPI_StatusType ECAL_SPI_Init(void)
{
    return ECAL_SPI_OK;
}

ECAL_SPI_StatusType ECAL_SPI_TransmitReceive16(uint16_t u16TxData, uint16_t *pu16RxData)
{
    (void)u16TxData;

    if (pu16RxData == (uint16_t *)0)
    {
        return ECAL_SPI_INVALID_PARAM;
    }

    *pu16RxData = 0U;
    return ECAL_SPI_OK;
}
