#include "driver/rmt_tx.h"
#include <stdint.h>

typedef struct ir_transmitter_handle {
  rmt_channel_handle_t tx_channel;
  rmt_encoder_handle_t nec_encoder;
  rmt_transmit_config_t transmit_config;
} ir_transmitter_handle_t;

void ir_transmitter_init(ir_transmitter_handle_t *t);
void ir_transmitter_deinit(ir_transmitter_handle_t *t);
esp_err_t ir_transmit(ir_transmitter_handle_t *t, uint16_t addr, uint16_t cmd);
void ir_receiver_task(void *arg);
