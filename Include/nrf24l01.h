#ifndef NRF24L01_H
#define NRF24L01_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NRF24L01_MAX_PAYLOAD_SIZE 32
#define NRF24L01_BUFFER_STATUS_BYTE_SIZE 1U
#define NRF24L01_BUFFER_STATUS_BYTE_FIXED_INDEX 0U
#define NRF24L01_RX_BUFFER_SIZE (NRF24L01_MAX_PAYLOAD_SIZE + NRF24L01_BUFFER_STATUS_BYTE_SIZE)
#define NRF24L01_ADDRESS_LENGTH_REGISTER_OFFSET 2U

#define NRF24L01_GET_FLAG_STATUS(BIT) (((BIT) != 0U) ? NRF24L01_FLAG_SET : NRF24L01_FLAG_RESET)

#define NRF24L01_R_REGISTER 0b00000000U
#define NRF24L01_W_REGISTER 0b00100000U

#define NRF24L01_R_W_REGISTER_MASK 0x1FU

#define NRF24L01_COMMAND_R_RX_PAYLOAD 0b01100001U
#define NRF24L01_COMMAND_W_TX_PAYLOAD 0b10100000U
#define NRF24L01_COMMAND_W_ACK_PAYLOAD 0b10101000U
#define NRF24L01_COMMAND_W_TX_PAYLOAD_NOACK 0b10110000U
#define NRF24L01_COMMAND_ACTIVATE 0b01010000U
#define NRF24L01_COMMAND_REUSE_TX_PL 0b11100011U
#define NRF24L01_COMMAND_R_RX_PL_WID 0b01100000U
#define NRF24L01_COMMAND_FLUSH_TX 0b11100001U
#define NRF24L01_COMMAND_FLUSH_RX 0b11100010U
#define NRF24L01_COMMAND_NOP 0b11111111U

#define NRF24L01_REGISTER_CONFIG_ADDRESS 0x00U
#define NRF24L01_REGISTER_CONFIG_FIELD_MASK_RX_DR (1U << 6U)
#define NRF24L01_REGISTER_CONFIG_FIELD_MASK_TX_DS (1U << 5U)
#define NRF24L01_REGISTER_CONFIG_FIELD_MASK_MAX_RT (1U << 4U)
#define NRF24L01_REGISTER_CONFIG_FIELD_EN_CRC (1U << 3U)
#define NRF24L01_REGISTER_CONFIG_FIELD_CRCO (1U << 2U)
#define NRF24L01_REGISTER_CONFIG_FIELD_PWR_UP (1U << 1U)
#define NRF24L01_REGISTER_CONFIG_FIELD_PRIM_RX (1U << 0U)

#define NRF24L01_REGISTER_EN_AA_ADDRESS 0x01U
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P5 (1U << 5U)
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P4 (1U << 4U)
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P3 (1U << 3U)
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P2 (1U << 2U)
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P1 (1U << 1U)
#define NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P0 (1U << 0U)

#define NRF24L01_REGISTER_EN_RXADDR_ADDRESS 0x02U
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P5 (1U << 5U)
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P4 (1U << 4U)
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P3 (1U << 3U)
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P2 (1U << 2U)
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P1 (1U << 1U)
#define NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P0 (1U << 0U)

#define NRF24L01_REGISTER_SETUP_AW_ADDRESS 0x03U

#define NRF24L01_REGISTER_SETUP_RETR_ADDRESS 0x04U
#define NRF24L01_REGISTER_SETUP_RETR_FIELD_ARD 0b11110000U
#define NRF24L01_REGISTER_SETUP_RETR_FIELD_ARC 0b00001111U
#define NRF24L01_REGISTER_SETUP_RETR_FIELD_ARD_SHIFT 4U

#define NRF24L01_REGISTER_RF_CH_ADDRESS 0x05U

#define NRF24L01_REGISTER_RF_SETUP_ADDRESS 0x06U
#define NRF24L01_REGISTER_RF_SETUP_FIELD_DR (1U << 3U)
#define NRF24L01_REGISTER_RF_SETUP_FIELD_PWR (0b11U << 1U)
#define NRF24L01_REGISTER_RF_SETUP_FIELD_LNA_HCURR (0b1U << 0U)
#define NRF24L01_REGISTER_RF_SETUP_FIELD_RF_DR_SHIFT 3U
#define NRF24L01_REGISTER_RF_SETUP_FIELD_RF_PWR_SHIFT 1U

#define NRF24L01_REGISTER_STATUS_ADDRESS 0x07U
#define NRF24L01_REGISTER_STATUS_FIELD_RX_DR (1U << 6U)
#define NRF24L01_REGISTER_STATUS_FIELD_TX_DS (1U << 5U)
#define NRF24L01_REGISTER_STATUS_FIELD_MAX_RT (1U << 4U)
#define NRF24L01_REGISTER_STATUS_FIELD_RX_P_NO (0b111 << 1U)
#define NRF24L01_REGISTER_STATUS_FIELD_TX_FULL (1U << 0U)

#define NRF24L01_REGISTER_OBSERVE_TX_ADDRESS 0x08U
#define NRF24L01_REGISTER_OBSERVE_TX_FIELD_PLOS_CNT 0b11110000U
#define NRF24L01_REGISTER_OBSERVE_TX_FIELD_ARC_CNT 0b00001111U
#define NRF24L01_REGISTER_OBSERVE_TX_FIELD_PLOS_CNT_SHIFT 4U

#define NRF24L01_REGISTER_CD_ADDRESS 0x09U
#define NRF24L01_REGISTER_RX_ADDR_P0_ADDRESS 0x0AU
#define NRF24L01_REGISTER_TX_ADDR_ADDRESS 0x10U
#define NRF24L01_REGISTER_RX_PW_P0_ADDRESS 0x11U

#define NRF24L01_REGISTER_FIFO_STATUS_ADDRESS 0x17U
#define NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_REUSE (1U << 6U)
#define NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_FULL (1U << 5U)
#define NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_EMPTY (1U << 4U)
#define NRF24L01_REGISTER_FIFO_STATUS_FIELD_RX_FULL (1U << 1U)
#define NRF24L01_REGISTER_FIFO_STATUS_FIELD_RX_EMPTY (1U << 0U)

#define NRF24L01_REGISTER_DYNPD_ADDRESS 0x1CU
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P0 (1U << 0U)
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P1 (1U << 1U)
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P2 (1U << 2U)
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P3 (1U << 3U)
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P4 (1U << 4U)
#define NRF24L01_REGISTER_DYNPD_FIELD_DPL_P5 (1U << 5U)

#define NRF24L01_REGISTER_FEATURE_ADDRESS 0x1DU
#define NRF24L01_REGISTER_FEATURE_FIELD_EN_DPL (1U << 2U)
#define NRF24L01_REGISTER_FEATURE_FIELD_EN_ACK_PAY (1U << 1U)
#define NRF24L01_REGISTER_FEATURE_FIELD_EN_DYN_ACK (1U << 0U)
#define NRF24L01_REGISTER_FEATURE_ACTIVATION_CODE 0x73U

typedef enum
{
    NRF24L01_FLAG_RESET = 0b00000000U,
    NRF24L01_FLAG_SET   = 0b00000001U
} NRF24L01_FLAG_STATUS;

typedef struct
{
    void (*transmitByte)(const uint8_t byte);
    void (*beginTransaction)(void);
    void (*endTransaction)(void);
    void (*taskYield)(void);
} NRF24L01_TRANSACTION_CONFIG;

typedef enum
{
    NRF24L01_AIR_DATA_RATE_1_MBPS = 0b0U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_DR_SHIFT,
    NRF24L01_AIR_DATA_RATE_2_MBPS = 0b1U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_DR_SHIFT
} NRF24L01_AIR_DATA_RATE;

typedef enum
{
    NRF24L01_RF_POWER_MINUS_18_DBM = 0b00U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_PWR_SHIFT,
    NRF24L01_RF_POWER_MINUS_12_DBM = 0b01U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_PWR_SHIFT,
    NRF24L01_RF_POWER_MINUS_6_DBM  = 0b10U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_PWR_SHIFT,
    NRF24L01_RF_POWER_0_DBM        = 0b11U << NRF24L01_REGISTER_RF_SETUP_FIELD_RF_PWR_SHIFT
} NRF24L01_RF_POWER;

typedef enum
{
    NRF24L01_RX_P_NO_PIPE0      = 0b00000000U,
    NRF24L01_RX_P_NO_PIPE1      = 0b00000010U,
    NRF24L01_RX_P_NO_PIPE2      = 0b00000100U,
    NRF24L01_RX_P_NO_PIPE3      = 0b00000110U,
    NRF24L01_RX_P_NO_PIPE4      = 0b00001000U,
    NRF24L01_RX_P_NO_PIPE5      = 0b00001010U,
    NRF24L01_RX_P_NO_NOT_USED   = 0b00001100U,
    NRF24L01_RX_P_NO_FIFO_EMPTY = 0b00001110U
} NRF24L01_RX_NO_PIPE;

typedef struct
{
    const NRF24L01_FLAG_STATUS mask_rx_dr;
    const NRF24L01_FLAG_STATUS mask_tx_ds;
    const NRF24L01_FLAG_STATUS mask_max_rt;
    const NRF24L01_FLAG_STATUS en_crc;
    const NRF24L01_FLAG_STATUS crco;
    const NRF24L01_FLAG_STATUS pwr_up;
    const NRF24L01_FLAG_STATUS prim_rx;
} NRF24L01_REGISTER_CONFIG;

typedef struct
{
    const NRF24L01_FLAG_STATUS rx_dr;
    const NRF24L01_FLAG_STATUS tx_ds;
    const NRF24L01_FLAG_STATUS max_rt;
    const NRF24L01_RX_NO_PIPE  rx_p_no;
    const NRF24L01_FLAG_STATUS tx_full;
} NRF24L01_REGISTER_STATUS;

typedef struct
{
    const NRF24L01_AIR_DATA_RATE air_data_rate;
    const NRF24L01_RF_POWER      rf_power;
    const NRF24L01_FLAG_STATUS   lna_hcurr;
} NRF24L01_REGISTER_RF;

typedef struct
{
    const uint8_t auto_retransmit_delay;
    const uint8_t auto_retransmit_count;
} NRF24L01_REGISTER_RETR;

typedef struct
{
    const uint8_t plos_cnt;
    const uint8_t arc_cnt;
} NRF24L01_REGISTER_OBSERVE_TX;

typedef struct
{
    const NRF24L01_FLAG_STATUS en_dpl;
    const NRF24L01_FLAG_STATUS en_ack_pay;
    const NRF24L01_FLAG_STATUS en_dyn_ack;
} NRF24L01_REGISTER_FEATURE;

typedef enum
{
    NRF24L01_PIPE_0 = 0b00000000U,
    NRF24L01_PIPE_1 = 0b00000001U,
    NRF24L01_PIPE_2 = 0b00000010U,
    NRF24L01_PIPE_3 = 0b00000011U,
    NRF24L01_PIPE_4 = 0b00000100U,
    NRF24L01_PIPE_5 = 0b00000101U
} NRF24L01_PIPE;

typedef enum
{
    NRF24L01_THREE_BYTES = 0b00000001U,
    NRF24L01_FOUR_BYTES  = 0b00000010U,
    NRF24L01_FIVE_BYTES  = 0b00000011U
} NRF24L01_REGISTER_ADDRESS_LENGTH;

typedef struct
{
    const NRF24L01_FLAG_STATUS pipe5_auto_ack;
    const NRF24L01_FLAG_STATUS pipe4_auto_ack;
    const NRF24L01_FLAG_STATUS pipe3_auto_ack;
    const NRF24L01_FLAG_STATUS pipe2_auto_ack;
    const NRF24L01_FLAG_STATUS pipe1_auto_ack;
    const NRF24L01_FLAG_STATUS pipe0_auto_ack;
} NRF24L01_REGISTER_EN_AA;

typedef struct
{
    const NRF24L01_FLAG_STATUS pipe5_enabled;
    const NRF24L01_FLAG_STATUS pipe4_enabled;
    const NRF24L01_FLAG_STATUS pipe3_enabled;
    const NRF24L01_FLAG_STATUS pipe2_enabled;
    const NRF24L01_FLAG_STATUS pipe1_enabled;
    const NRF24L01_FLAG_STATUS pipe0_enabled;
} NRF24L01_REGISTER_EN_RXADDR;

typedef struct
{
    const NRF24L01_FLAG_STATUS pipe0;
    const NRF24L01_FLAG_STATUS pipe1;
    const NRF24L01_FLAG_STATUS pipe2;
    const NRF24L01_FLAG_STATUS pipe3;
    const NRF24L01_FLAG_STATUS pipe4;
    const NRF24L01_FLAG_STATUS pipe5;
} NRF24L01_DYNPD_PIPE;

typedef struct
{
    const NRF24L01_PIPE                    pipe;
    const NRF24L01_REGISTER_ADDRESS_LENGTH address_length;
    uint8_t *const                         address_lsb_first;
} NRF24L01_PIPE_ADDRESS;

typedef struct
{
    const NRF24L01_FLAG_STATUS tx_reuse;
    const NRF24L01_FLAG_STATUS tx_full;
    const NRF24L01_FLAG_STATUS tx_empty;
    const NRF24L01_FLAG_STATUS rx_full;
    const NRF24L01_FLAG_STATUS rx_empty;
} NRF24L01_REGISTER_FIFO_STATUS;

typedef struct
{
    const uint8_t *const payload_buffer;
    const uint8_t        payload_size;
    const NRF24L01_PIPE  pipe;
} NRF24L01_ACK_PAYLOAD;

typedef struct
{
    const uint8_t        register_address;
    const uint8_t *const data;
    const uint8_t        data_size;
} NRF24L01_REGISTER_WRITE_DATA;

void NRF24L01_Init(NRF24L01_TRANSACTION_CONFIG *new_transaction_config);

NRF24L01_REGISTER_STATUS     NRF24L01_GetStatus(void);
NRF24L01_REGISTER_STATUS     NRF24L01_ClearStatus(const NRF24L01_REGISTER_STATUS register_status);
NRF24L01_REGISTER_CONFIG     NRF24L01_GetCoreConfig(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetCoreConfig(const NRF24L01_REGISTER_CONFIG register_core_config);
uint8_t                      NRF24L01_GetFrequencyChannel(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetFrequencyChannel(const uint8_t rf_channel);
NRF24L01_REGISTER_RF         NRF24L01_GetRFConfig(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetRFConfig(const NRF24L01_REGISTER_RF register_rf);
bool                         NRF24L01_IsCarrierDetected(void);
NRF24L01_REGISTER_RETR       NRF24L01_GetAutomaticRetransmissionConfig(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetAutomaticRetransmissionConfig(const NRF24L01_REGISTER_RETR auto_retransmission_register);
NRF24L01_REGISTER_OBSERVE_TX NRF24L01_GetObserveTx(void);
NRF24L01_REGISTER_EN_AA      NRF24L01_GetAutoAckConfig(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetAutoAckConfig(const NRF24L01_REGISTER_EN_AA register_en_aa);
NRF24L01_REGISTER_FEATURE    NRF24L01_GetFeatureConfig(void);
NRF24L01_REGISTER_STATUS     NRF24L01_SetFeatureConfig(NRF24L01_REGISTER_FEATURE feature_register);
NRF24L01_REGISTER_STATUS     NRF24L01_ToggleFeaturesActivation(void);

NRF24L01_REGISTER_ADDRESS_LENGTH NRF24L01_GetPipeAddressLength(void);
NRF24L01_REGISTER_STATUS         NRF24L01_SetPipeAddressLength(const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length);
NRF24L01_REGISTER_STATUS NRF24L01_GetTransmitAddress(uint8_t *const tx_address, const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length);
NRF24L01_REGISTER_STATUS NRF24L01_SetTransmitAddress(const uint8_t *const tx_address, const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length);
NRF24L01_REGISTER_STATUS NRF24L01_GetPipeAddress(const NRF24L01_PIPE_ADDRESS pipe_address);
NRF24L01_REGISTER_STATUS NRF24L01_SetPipeAddress(const NRF24L01_PIPE_ADDRESS pipe_address);
NRF24L01_REGISTER_EN_RXADDR NRF24L01_GetRxPipeEnableConfig(void);
NRF24L01_REGISTER_STATUS    NRF24L01_SetRxPipeEnableConfig(const NRF24L01_REGISTER_EN_RXADDR register_en_rxaddr);
NRF24L01_DYNPD_PIPE         NRF24L01_GetDynamicPipeConfig(void);
NRF24L01_REGISTER_STATUS    NRF24L01_SetDynamicPipeConfig(const NRF24L01_DYNPD_PIPE dynamic_pipe_config);

uint8_t                       NRF24L01_GetRxPayloadLength(const NRF24L01_PIPE pipe);
NRF24L01_REGISTER_STATUS      NRF24L01_SetRxPayloadLength(const NRF24L01_PIPE pipe, const uint8_t new_payload_length);
NRF24L01_REGISTER_STATUS      NRF24L01_GetRxPayload(uint8_t *const payload_buffer, const uint8_t payload_length);
uint8_t                       NRF24L01_GetDynamicPayloadLength(void);
NRF24L01_REGISTER_STATUS      NRF24L01_WriteTxPayload(const uint8_t *payload_buffer, const uint8_t payload_length);
NRF24L01_REGISTER_STATUS      NRF24L01_WriteTxPayloadNoAck(const uint8_t *payload_buffer, const uint8_t payload_length);
NRF24L01_REGISTER_STATUS      NRF24L01_WriteAckPayload(const NRF24L01_ACK_PAYLOAD ack_payload);
NRF24L01_REGISTER_STATUS      NRF24L01_EnableReuseTxPayload(void);
NRF24L01_REGISTER_STATUS      NRF24L01_FlushTxFifo(void);
NRF24L01_REGISTER_STATUS      NRF24L01_FlushRxFifo(void);
NRF24L01_REGISTER_FIFO_STATUS NRF24L01_GetFifoStatus(void);

void                     NRF24L01_BeginTransaction(void);
void                     NRF24L01_EndTransaction(void);
NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_ReadRegister(const uint8_t register_address, const size_t bytes_to_read);
NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_WriteRegister(const NRF24L01_REGISTER_WRITE_DATA register_write_data);
NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_ExecuteCommand(const uint8_t command, const size_t bytes_to_read);

void NRF24L01_TRANSACTION_TransmitByte(const uint8_t data);
void NRF24L01_TRANSACTION_TransmitNBytes(const uint8_t *data, size_t n_bytes);
void NRF24L01_TRANSACTION_TransmitNop(const size_t count);
void NRF24L01_TRANSACTION_WaitBufferBytes(const size_t bytes);

uint8_t                  NRF24L01_CalculateAddressLength(const NRF24L01_REGISTER_ADDRESS_LENGTH address_length);
uint8_t                  NRF24L01_CalculateRxPayloadLengthRegisterAddress(const NRF24L01_PIPE pipe);
uint8_t                  NRF24L01_CalculatePipeRegisterAddress(const NRF24L01_PIPE pipe);
size_t                   NRF24L01_CalculatePipeAddressLength(const NRF24L01_PIPE pipe, const NRF24L01_REGISTER_ADDRESS_LENGTH address_length);
NRF24L01_REGISTER_STATUS NRF24L01_GetStatusRegisterFromBuffer(void);
NRF24L01_REGISTER_STATUS NRF24L01_ParseStatusRegister(const uint8_t raw_status_register);
uint8_t                  NRF24L01_StatusRegisterToByte(const NRF24L01_REGISTER_STATUS register_status);
uint8_t                  NRF24L01_RegisterConfigToByte(const NRF24L01_REGISTER_CONFIG register_config);
uint8_t                  NRF24L01_RFRegisterToByte(const NRF24L01_REGISTER_RF register_rf);
uint8_t                  NRF24L01_RetrRegisterToByte(const NRF24L01_REGISTER_RETR register_retr);
uint8_t                  NRF24L01_RegisterAutoAckToByte(const NRF24L01_REGISTER_EN_AA register_en_aa);
uint8_t                  NRF24L01_EnRxAddrRegisterToByte(const NRF24L01_REGISTER_EN_RXADDR register_en_rxaddr);
uint8_t                  NRF24L01_FeatureRegisterToByte(const NRF24L01_REGISTER_FEATURE register_feature);
uint8_t                  NRF24L01_DynamicPipeRegisterToByte(const NRF24L01_DYNPD_PIPE pipe_config);

ptrdiff_t NRF24L01_PacketGetHeadOffset(void);
void      NRF24L01_PutPacketByteToBuffer(const uint8_t packet_byte);
void      NRF24L01_CopyPacketBuffer(uint8_t dest[], const volatile uint8_t *const from, const size_t n);
void      NRF24L01_ResetPacket(void);
void      NRF24L01_ResetPacketHead(void);
void      NRF24L01_ResetPacketBuffer(void);

#endif // NRF24L01_H
