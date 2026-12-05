#include "nrf24l01.h"

static struct
{
    volatile uint8_t rx_buffer[NRF24L01_RX_BUFFER_SIZE];
    volatile uint8_t *volatile rx_buffer_head;
    volatile uint8_t *volatile rx_payload_tail;
} packet;

static NRF24L01_TRANSACTION_CONFIG *transaction_config;

void NRF24L01_Init(NRF24L01_TRANSACTION_CONFIG *new_transaction_config)
{
    NRF24L01_ResetPacketHead();
    transaction_config = new_transaction_config;
}

NRF24L01_REGISTER_STATUS NRF24L01_GetStatus(void)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS register_status = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_NOP, 0U);
    NRF24L01_EndTransaction();

    return register_status;
}

NRF24L01_REGISTER_STATUS NRF24L01_ClearStatus(const NRF24L01_REGISTER_STATUS register_status)
{
    const uint8_t                      raw_status_register = NRF24L01_StatusRegisterToByte(register_status);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = NRF24L01_REGISTER_STATUS_ADDRESS,
                                                              .data             = &raw_status_register,
                                                              .data_size        = sizeof(raw_status_register)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS previous_status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return previous_status_register;
}

NRF24L01_REGISTER_CONFIG NRF24L01_GetCoreConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_CONFIG_ADDRESS, 1U);
    const uint8_t raw_config_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_CONFIG){.mask_rx_dr  = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_MASK_RX_DR),
                                      .mask_tx_ds  = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_MASK_TX_DS),
                                      .mask_max_rt = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_MASK_MAX_RT),
                                      .en_crc      = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_EN_CRC),
                                      .crco        = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_CRCO),
                                      .pwr_up      = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_PWR_UP),
                                      .prim_rx     = NRF24L01_GET_FLAG_STATUS(raw_config_register & NRF24L01_REGISTER_CONFIG_FIELD_PRIM_RX)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetCoreConfig(const NRF24L01_REGISTER_CONFIG register_core_config)
{
    const uint8_t                      raw_register_config = NRF24L01_RegisterConfigToByte(register_core_config);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = NRF24L01_REGISTER_CONFIG_ADDRESS,
                                                              .data             = &raw_register_config,
                                                              .data_size        = sizeof(raw_register_config)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

uint8_t NRF24L01_GetFrequencyChannel(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_RF_CH_ADDRESS, 1U);
    const uint8_t frequency_channel = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return frequency_channel;
}

NRF24L01_REGISTER_STATUS NRF24L01_SetFrequencyChannel(const uint8_t rf_channel)
{
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = NRF24L01_REGISTER_RF_CH_ADDRESS,
                                                              .data             = &rf_channel,
                                                              .data_size        = sizeof(rf_channel)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_RF NRF24L01_GetRFConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_RF_SETUP_ADDRESS, 1U);
    const uint8_t raw_rf_config_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_RF){.air_data_rate = raw_rf_config_register & NRF24L01_REGISTER_RF_SETUP_FIELD_DR,
                                  .rf_power      = raw_rf_config_register & NRF24L01_REGISTER_RF_SETUP_FIELD_PWR,
                                  .lna_hcurr     = NRF24L01_GET_FLAG_STATUS(raw_rf_config_register & NRF24L01_REGISTER_RF_SETUP_FIELD_LNA_HCURR)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetRFConfig(const NRF24L01_REGISTER_RF register_rf)
{
    const uint8_t                      raw_rf_config_register = NRF24L01_RFRegisterToByte(register_rf);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data    = {.register_address = NRF24L01_REGISTER_RF_SETUP_ADDRESS,
                                                                 .data             = &raw_rf_config_register,
                                                                 .data_size        = sizeof(raw_rf_config_register)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

bool NRF24L01_IsCarrierDetected(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_CD_ADDRESS, 1U);
    const uint8_t raw_cd_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return raw_cd_register != 0U;
}

NRF24L01_REGISTER_RETR NRF24L01_GetAutomaticRetransmissionConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_SETUP_RETR_ADDRESS, 1U);
    const uint8_t raw_auto_retransmission_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_RETR){.auto_retransmit_delay = (raw_auto_retransmission_register & NRF24L01_REGISTER_SETUP_RETR_FIELD_ARD) >>
                                                             NRF24L01_REGISTER_SETUP_RETR_FIELD_ARD_SHIFT,
                                    .auto_retransmit_count = (raw_auto_retransmission_register & NRF24L01_REGISTER_SETUP_RETR_FIELD_ARC)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetAutomaticRetransmissionConfig(const NRF24L01_REGISTER_RETR auto_retransmission_register)
{
    const uint8_t                      raw_auto_retransmission_register = NRF24L01_RetrRegisterToByte(auto_retransmission_register);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data              = {.register_address = NRF24L01_REGISTER_SETUP_RETR_ADDRESS,
                                                                           .data             = &raw_auto_retransmission_register,
                                                                           .data_size        = sizeof(raw_auto_retransmission_register)};
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_OBSERVE_TX NRF24L01_GetObserveTx(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_OBSERVE_TX_ADDRESS, 1U);
    const uint8_t raw_observe_tx_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_OBSERVE_TX){.arc_cnt  = raw_observe_tx_register & NRF24L01_REGISTER_OBSERVE_TX_FIELD_ARC_CNT,
                                          .plos_cnt = (raw_observe_tx_register & NRF24L01_REGISTER_OBSERVE_TX_FIELD_PLOS_CNT) >>
                                                      NRF24L01_REGISTER_OBSERVE_TX_FIELD_PLOS_CNT_SHIFT};
}

NRF24L01_REGISTER_EN_AA NRF24L01_GetAutoAckConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_EN_AA_ADDRESS, 1U);
    const uint8_t raw_auto_ack_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_EN_AA){.pipe0_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P0),
                                     .pipe1_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P1),
                                     .pipe2_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P2),
                                     .pipe3_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P3),
                                     .pipe4_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P4),
                                     .pipe5_auto_ack = NRF24L01_GET_FLAG_STATUS(raw_auto_ack_register & NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P5)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetAutoAckConfig(const NRF24L01_REGISTER_EN_AA register_en_aa)
{
    const uint8_t                      raw_auto_ack_register = NRF24L01_RegisterAutoAckToByte(register_en_aa);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data   = {.register_address = NRF24L01_REGISTER_EN_AA_ADDRESS,
                                                                .data             = &raw_auto_ack_register,
                                                                .data_size        = sizeof(raw_auto_ack_register)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_FEATURE NRF24L01_GetFeatureConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_FEATURE_ADDRESS, 1U);
    const uint8_t raw_feature_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_FEATURE){.en_ack_pay = NRF24L01_GET_FLAG_STATUS(raw_feature_register & NRF24L01_REGISTER_FEATURE_FIELD_EN_ACK_PAY),
                                       .en_dpl     = NRF24L01_GET_FLAG_STATUS(raw_feature_register & NRF24L01_REGISTER_FEATURE_FIELD_EN_DPL),
                                       .en_dyn_ack = NRF24L01_GET_FLAG_STATUS(raw_feature_register & NRF24L01_REGISTER_FEATURE_FIELD_EN_DYN_ACK)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetFeatureConfig(NRF24L01_REGISTER_FEATURE feature_register)
{
    const uint8_t                      raw_feature_register = NRF24L01_FeatureRegisterToByte(feature_register);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data  = {.register_address = NRF24L01_REGISTER_FEATURE_ADDRESS,
                                                               .data             = &raw_feature_register,
                                                               .data_size        = sizeof(raw_feature_register)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_ToggleFeaturesActivation(void)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_ACTIVATE, 0U);
    NRF24L01_TRANSACTION_TransmitByte(NRF24L01_REGISTER_FEATURE_ACTIVATION_CODE);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_ADDRESS_LENGTH NRF24L01_GetPipeAddressLength(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_SETUP_AW_ADDRESS, 1U);
    const uint8_t raw_address_length_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_ADDRESS_LENGTH)raw_address_length_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_SetPipeAddressLength(const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length)
{
    const uint8_t                      raw_register_address_length = register_address_length;
    const NRF24L01_REGISTER_WRITE_DATA register_write_data         = {.register_address = NRF24L01_REGISTER_SETUP_AW_ADDRESS,
                                                                      .data             = &raw_register_address_length,
                                                                      .data_size        = 1U};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_GetTransmitAddress(uint8_t *const tx_address, const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length)
{
    const uint8_t raw_address_length = NRF24L01_CalculateAddressLength(register_address_length);

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_TX_ADDR_ADDRESS, raw_address_length);
    NRF24L01_CopyPacketBuffer(tx_address, packet.rx_payload_tail, raw_address_length);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_SetTransmitAddress(const uint8_t *const tx_address, const NRF24L01_REGISTER_ADDRESS_LENGTH register_address_length)
{
    const uint8_t                      raw_address_length  = NRF24L01_CalculateAddressLength(register_address_length);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = NRF24L01_REGISTER_TX_ADDR_ADDRESS,
                                                              .data             = tx_address,
                                                              .data_size        = raw_address_length};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_GetPipeAddress(const NRF24L01_PIPE_ADDRESS pipe_address)
{
    const size_t  address_length      = NRF24L01_CalculatePipeAddressLength(pipe_address.pipe, pipe_address.address_length);
    const uint8_t rx_register_address = NRF24L01_CalculatePipeRegisterAddress(pipe_address.pipe);

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ReadRegister(rx_register_address, address_length);
    NRF24L01_CopyPacketBuffer(pipe_address.address_lsb_first, packet.rx_payload_tail, address_length);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_SetPipeAddress(const NRF24L01_PIPE_ADDRESS pipe_address)
{
    const size_t                       address_length      = NRF24L01_CalculatePipeAddressLength(pipe_address.pipe, pipe_address.address_length);
    const uint8_t                      rx_address_register = NRF24L01_CalculatePipeRegisterAddress(pipe_address.pipe);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = rx_address_register,
                                                              .data             = pipe_address.address_lsb_first,
                                                              .data_size        = address_length};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_EN_RXADDR NRF24L01_GetRxPipeEnableConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_EN_RXADDR_ADDRESS, 1U);
    const uint8_t raw_rx_pipe_enable_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_REGISTER_EN_RXADDR){
        .pipe0_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P0),
        .pipe1_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P1),
        .pipe2_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P2),
        .pipe3_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P3),
        .pipe4_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P4),
        .pipe5_enabled = NRF24L01_GET_FLAG_STATUS(raw_rx_pipe_enable_register & NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P5)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetRxPipeEnableConfig(const NRF24L01_REGISTER_EN_RXADDR register_en_rxaddr)
{
    const uint8_t                      raw_register_config = NRF24L01_EnRxAddrRegisterToByte(register_en_rxaddr);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data = {.register_address = NRF24L01_REGISTER_EN_RXADDR_ADDRESS,
                                                              .data             = &raw_register_config,
                                                              .data_size        = sizeof(raw_register_config)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_DYNPD_PIPE NRF24L01_GetDynamicPipeConfig(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_DYNPD_ADDRESS, 1U);
    const uint8_t raw_pipe_config = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (NRF24L01_DYNPD_PIPE){.pipe0 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P0),
                                 .pipe1 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P1),
                                 .pipe2 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P2),
                                 .pipe3 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P3),
                                 .pipe4 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P4),
                                 .pipe5 = NRF24L01_GET_FLAG_STATUS(raw_pipe_config & NRF24L01_REGISTER_DYNPD_FIELD_DPL_P5)};
}

NRF24L01_REGISTER_STATUS NRF24L01_SetDynamicPipeConfig(const NRF24L01_DYNPD_PIPE dynamic_pipe_config)
{
    uint8_t                      raw_dynamic_pipe_config = NRF24L01_DynamicPipeRegisterToByte(dynamic_pipe_config);
    NRF24L01_REGISTER_WRITE_DATA register_write_data     = {.register_address = NRF24L01_REGISTER_DYNPD_ADDRESS,
                                                            .data             = &raw_dynamic_pipe_config,
                                                            .data_size        = sizeof(raw_dynamic_pipe_config)};

    NRF24L01_BeginTransaction();
    NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

uint8_t NRF24L01_GetRxPayloadLength(const NRF24L01_PIPE pipe)
{
    const uint8_t rx_address_register = NRF24L01_CalculateRxPayloadLengthRegisterAddress(pipe);

    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(rx_address_register, 1U);
    const uint8_t payload_size = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return payload_size;
}

NRF24L01_REGISTER_STATUS NRF24L01_SetRxPayloadLength(const NRF24L01_PIPE pipe, const uint8_t new_payload_length)
{
    const uint8_t                      rx_payload_length_register_address = NRF24L01_CalculateRxPayloadLengthRegisterAddress(pipe);
    const NRF24L01_REGISTER_WRITE_DATA register_write_data                = {.register_address = rx_payload_length_register_address,
                                                                             .data             = &new_payload_length,
                                                                             .data_size        = sizeof(new_payload_length)};

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_WriteRegister(register_write_data);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_GetRxPayload(uint8_t *const payload_buffer, const uint8_t payload_length)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_R_RX_PAYLOAD, payload_length);
    NRF24L01_CopyPacketBuffer(payload_buffer, packet.rx_payload_tail, payload_length);
    NRF24L01_EndTransaction();

    return status_register;
}

uint8_t NRF24L01_GetDynamicPayloadLength(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_R_RX_PL_WID, 1U);
    const uint8_t payload_length = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return payload_length;
}

NRF24L01_REGISTER_STATUS NRF24L01_WriteTxPayload(const uint8_t *payload_buffer, const uint8_t payload_length)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_W_TX_PAYLOAD, 0U);
    NRF24L01_TRANSACTION_TransmitNBytes(payload_buffer, payload_length);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_WriteTxPayloadNoAck(const uint8_t *payload_buffer, const uint8_t payload_length)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_W_TX_PAYLOAD_NOACK, 0U);
    NRF24L01_TRANSACTION_TransmitNBytes(payload_buffer, payload_length);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_WriteAckPayload(const NRF24L01_ACK_PAYLOAD ack_payload)
{
    const uint8_t command = NRF24L01_COMMAND_W_ACK_PAYLOAD | ack_payload.pipe;

    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(command, 0U);
    NRF24L01_TRANSACTION_TransmitNBytes(ack_payload.payload_buffer, ack_payload.payload_size);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_EnableReuseTxPayload(void)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_REUSE_TX_PL, 0U);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_FlushTxFifo(void)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_FLUSH_TX, 0U);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_STATUS NRF24L01_FlushRxFifo(void)
{
    NRF24L01_BeginTransaction();
    const NRF24L01_REGISTER_STATUS status_register = NRF24L01_TRANSACTION_ExecuteCommand(NRF24L01_COMMAND_FLUSH_RX, 0U);
    NRF24L01_EndTransaction();

    return status_register;
}

NRF24L01_REGISTER_FIFO_STATUS NRF24L01_GetFifoStatus(void)
{
    NRF24L01_BeginTransaction();
    NRF24L01_TRANSACTION_ReadRegister(NRF24L01_REGISTER_FIFO_STATUS_ADDRESS, 1U);
    const uint8_t raw_fifo_status_register = *packet.rx_payload_tail;
    NRF24L01_EndTransaction();

    return (
        NRF24L01_REGISTER_FIFO_STATUS){.rx_empty = NRF24L01_GET_FLAG_STATUS(raw_fifo_status_register & NRF24L01_REGISTER_FIFO_STATUS_FIELD_RX_EMPTY),
                                       .rx_full  = NRF24L01_GET_FLAG_STATUS(raw_fifo_status_register & NRF24L01_REGISTER_FIFO_STATUS_FIELD_RX_FULL),
                                       .tx_empty = NRF24L01_GET_FLAG_STATUS(raw_fifo_status_register & NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_EMPTY),
                                       .tx_full  = NRF24L01_GET_FLAG_STATUS(raw_fifo_status_register & NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_FULL),
                                       .tx_reuse = NRF24L01_GET_FLAG_STATUS(raw_fifo_status_register & NRF24L01_REGISTER_FIFO_STATUS_FIELD_TX_REUSE)};
}

void NRF24L01_BeginTransaction(void)
{
    transaction_config->beginTransaction();
}

void NRF24L01_EndTransaction(void)
{
    NRF24L01_ResetPacket();
    transaction_config->endTransaction();
}

NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_ReadRegister(const uint8_t register_address, const size_t bytes_to_read)
{
    const uint8_t r_register_address = NRF24L01_R_REGISTER | (register_address & NRF24L01_R_W_REGISTER_MASK);

    NRF24L01_TRANSACTION_TransmitByte(r_register_address);
    NRF24L01_TRANSACTION_TransmitNop(bytes_to_read);

    return NRF24L01_GetStatusRegisterFromBuffer();
}

NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_WriteRegister(const NRF24L01_REGISTER_WRITE_DATA register_write_data)
{
    const uint8_t w_register_address = NRF24L01_W_REGISTER | (register_write_data.register_address & NRF24L01_R_W_REGISTER_MASK);

    NRF24L01_TRANSACTION_TransmitByte(w_register_address);
    NRF24L01_TRANSACTION_TransmitNBytes(register_write_data.data, register_write_data.data_size);

    return NRF24L01_GetStatusRegisterFromBuffer();
}

NRF24L01_REGISTER_STATUS NRF24L01_TRANSACTION_ExecuteCommand(const uint8_t command, const size_t bytes_to_read)
{
    NRF24L01_TRANSACTION_TransmitByte(command);
    NRF24L01_TRANSACTION_TransmitNop(bytes_to_read);

    return NRF24L01_GetStatusRegisterFromBuffer();
}

void NRF24L01_TRANSACTION_TransmitByte(const uint8_t data)
{
    const size_t packet_head_offset = NRF24L01_PacketGetHeadOffset();
    transaction_config->transmitByte(data);
    NRF24L01_TRANSACTION_WaitBufferBytes(packet_head_offset + 1U);
}

void NRF24L01_TRANSACTION_TransmitNBytes(const uint8_t *data, size_t n_bytes)
{
    for (size_t i = 0; i < n_bytes; i++)
    {
        NRF24L01_TRANSACTION_TransmitByte(data[i]);
    }
}

void NRF24L01_TRANSACTION_TransmitNop(const size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        NRF24L01_TRANSACTION_TransmitByte(NRF24L01_COMMAND_NOP);
    }
}

void NRF24L01_TRANSACTION_WaitBufferBytes(const size_t bytes)
{
    while ((size_t)NRF24L01_PacketGetHeadOffset() < bytes)
    {
        transaction_config->taskYield();
    }
}

uint8_t NRF24L01_CalculateAddressLength(const NRF24L01_REGISTER_ADDRESS_LENGTH address_length)
{
    return (uint8_t)address_length + NRF24L01_ADDRESS_LENGTH_REGISTER_OFFSET;
}

uint8_t NRF24L01_CalculateRxPayloadLengthRegisterAddress(const NRF24L01_PIPE pipe)
{
    return NRF24L01_REGISTER_RX_PW_P0_ADDRESS + pipe;
}

uint8_t NRF24L01_CalculatePipeRegisterAddress(const NRF24L01_PIPE pipe)
{
    return NRF24L01_REGISTER_RX_ADDR_P0_ADDRESS + pipe;
}

size_t NRF24L01_CalculatePipeAddressLength(const NRF24L01_PIPE pipe, const NRF24L01_REGISTER_ADDRESS_LENGTH address_length)
{
    return (pipe <= NRF24L01_PIPE_1) ? ((size_t)address_length + NRF24L01_ADDRESS_LENGTH_REGISTER_OFFSET) : 1U;
}

NRF24L01_REGISTER_STATUS NRF24L01_GetStatusRegisterFromBuffer(void)
{
    const uint8_t raw_register_status = packet.rx_buffer[NRF24L01_BUFFER_STATUS_BYTE_FIXED_INDEX];
    return NRF24L01_ParseStatusRegister(raw_register_status);
}

NRF24L01_REGISTER_STATUS NRF24L01_ParseStatusRegister(const uint8_t raw_status_register)
{
    return (NRF24L01_REGISTER_STATUS){.rx_dr   = NRF24L01_GET_FLAG_STATUS(raw_status_register & NRF24L01_REGISTER_STATUS_FIELD_RX_DR),
                                      .tx_ds   = NRF24L01_GET_FLAG_STATUS(raw_status_register & NRF24L01_REGISTER_STATUS_FIELD_TX_DS),
                                      .max_rt  = NRF24L01_GET_FLAG_STATUS(raw_status_register & NRF24L01_REGISTER_STATUS_FIELD_MAX_RT),
                                      .rx_p_no = (NRF24L01_RX_NO_PIPE)(raw_status_register & NRF24L01_REGISTER_STATUS_FIELD_RX_P_NO),
                                      .tx_full = NRF24L01_GET_FLAG_STATUS(raw_status_register & NRF24L01_REGISTER_STATUS_FIELD_TX_FULL)};
}

uint8_t NRF24L01_StatusRegisterToByte(const NRF24L01_REGISTER_STATUS register_status)
{
    return (uint8_t)((register_status.rx_dr ? NRF24L01_REGISTER_STATUS_FIELD_RX_DR : 0U) |
                     (register_status.tx_ds ? NRF24L01_REGISTER_STATUS_FIELD_TX_DS : 0U) |
                     (register_status.max_rt ? NRF24L01_REGISTER_STATUS_FIELD_MAX_RT : 0U));
}

uint8_t NRF24L01_RegisterConfigToByte(const NRF24L01_REGISTER_CONFIG register_config)
{
    return (register_config.mask_rx_dr ? NRF24L01_REGISTER_CONFIG_FIELD_MASK_RX_DR : 0U) |
           (register_config.mask_tx_ds ? NRF24L01_REGISTER_CONFIG_FIELD_MASK_TX_DS : 0U) |
           (register_config.mask_max_rt ? NRF24L01_REGISTER_CONFIG_FIELD_MASK_MAX_RT : 0U) |
           (register_config.en_crc ? NRF24L01_REGISTER_CONFIG_FIELD_EN_CRC : 0U) | (register_config.crco ? NRF24L01_REGISTER_CONFIG_FIELD_CRCO : 0U) |
           (register_config.pwr_up ? NRF24L01_REGISTER_CONFIG_FIELD_PWR_UP : 0U) |
           (register_config.prim_rx ? NRF24L01_REGISTER_CONFIG_FIELD_PRIM_RX : 0U);
}

uint8_t NRF24L01_RFRegisterToByte(const NRF24L01_REGISTER_RF register_rf)
{
    return register_rf.air_data_rate | register_rf.rf_power | register_rf.lna_hcurr;
}

uint8_t NRF24L01_RetrRegisterToByte(const NRF24L01_REGISTER_RETR register_retr)
{
    return (register_retr.auto_retransmit_delay << NRF24L01_REGISTER_SETUP_RETR_FIELD_ARD_SHIFT) | register_retr.auto_retransmit_count;
}

uint8_t NRF24L01_RegisterAutoAckToByte(const NRF24L01_REGISTER_EN_AA register_en_aa)
{
    return (register_en_aa.pipe0_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P0 : 0U) |
           (register_en_aa.pipe1_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P1 : 0U) |
           (register_en_aa.pipe2_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P2 : 0U) |
           (register_en_aa.pipe3_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P3 : 0U) |
           (register_en_aa.pipe4_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P4 : 0U) |
           (register_en_aa.pipe5_auto_ack ? NRF24L01_REGISTER_EN_AA_FIELD_ENAA_P5 : 0U);
}

uint8_t NRF24L01_EnRxAddrRegisterToByte(const NRF24L01_REGISTER_EN_RXADDR register_en_rxaddr)
{
    return (register_en_rxaddr.pipe5_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P5 : 0U) |
           (register_en_rxaddr.pipe4_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P4 : 0U) |
           (register_en_rxaddr.pipe3_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P3 : 0U) |
           (register_en_rxaddr.pipe2_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P2 : 0U) |
           (register_en_rxaddr.pipe1_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P1 : 0U) |
           (register_en_rxaddr.pipe0_enabled ? NRF24L01_REGISTER_EN_RXADDR_FIELD_ERX_P0 : 0U);
}

uint8_t NRF24L01_FeatureRegisterToByte(const NRF24L01_REGISTER_FEATURE register_feature)
{
    return (register_feature.en_ack_pay ? NRF24L01_REGISTER_FEATURE_FIELD_EN_ACK_PAY : 0U) |
           (register_feature.en_dpl ? NRF24L01_REGISTER_FEATURE_FIELD_EN_DPL : 0U) |
           (register_feature.en_dyn_ack ? NRF24L01_REGISTER_FEATURE_FIELD_EN_DYN_ACK : 0U);
}

uint8_t NRF24L01_DynamicPipeRegisterToByte(const NRF24L01_DYNPD_PIPE pipe_config)
{
    return (pipe_config.pipe5 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P5 : 0U) | (pipe_config.pipe4 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P4 : 0U) |
           (pipe_config.pipe3 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P3 : 0U) | (pipe_config.pipe2 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P2 : 0U) |
           (pipe_config.pipe1 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P1 : 0U) | (pipe_config.pipe0 ? NRF24L01_REGISTER_DYNPD_FIELD_DPL_P0 : 0U);
}

ptrdiff_t NRF24L01_PacketGetHeadOffset(void)
{
    return packet.rx_buffer_head - &packet.rx_buffer[0];
}

void NRF24L01_PutPacketByteToBuffer(const uint8_t packet_byte)
{
    *packet.rx_buffer_head++ = packet_byte;
}

void NRF24L01_CopyPacketBuffer(uint8_t dest[], const volatile uint8_t *const from, const size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        dest[i] = from[i];
    }
}

void NRF24L01_ResetPacket(void)
{
    NRF24L01_ResetPacketHead();
    NRF24L01_ResetPacketBuffer();
}

void NRF24L01_ResetPacketHead(void)
{
    volatile uint8_t *const first_buffer_cell = &packet.rx_buffer[NRF24L01_BUFFER_STATUS_BYTE_FIXED_INDEX];
    packet.rx_buffer_head                     = first_buffer_cell;
    packet.rx_payload_tail                    = first_buffer_cell + NRF24L01_BUFFER_STATUS_BYTE_SIZE;
}

void NRF24L01_ResetPacketBuffer(void)
{
    for (size_t i = 0; i < sizeof(packet.rx_buffer); i++)
    {
        packet.rx_buffer[i] = 0;
    }
}
