#include <driver/mcpwm_prelude.h>

// Twoje piny z SSTC_v1
const int PIN_HIN_A = 25;
const int PIN_LIN_A = 26;
const int PIN_HIN_B = 27;
const int PIN_LIN_B = 32;

const int PIN_POT_FREQ = 34;
const int PIN_POT_DUTY = 35;
const int PIN_POT_BPS  = 33;

const uint32_t TIMER_RES_HZ = 80000000;
const uint32_t DEADTIME_TICKS = 24;

mcpwm_timer_handle_t timer = NULL;
mcpwm_cmpr_handle_t cmpA = NULL, cmpB = NULL;
mcpwm_gen_handle_t genHA = NULL, genLA = NULL, genHB = NULL, genLB = NULL;

uint32_t current_freq = 600000;

void applyFrequency(uint32_t freq_hz) {
  uint32_t period = TIMER_RES_HZ / freq_hz;
  if (period < DEADTIME_TICKS * 4) period = DEADTIME_TICKS * 4;
  mcpwm_timer_set_period(timer, period);
  mcpwm_comparator_set_compare_value(cmpA, period / 2);
  mcpwm_comparator_set_compare_value(cmpB, period / 2);
}

void setBridgeOff() {
  mcpwm_generator_set_force_level(genHA, 0, true);
  mcpwm_generator_set_force_level(genLA, 0, true);
  mcpwm_generator_set_force_level(genHB, 0, true);
  mcpwm_generator_set_force_level(genLB, 0, true);
}

void setPrechargeLowSides() {
  mcpwm_generator_set_force_level(genHA, 0, true);
  mcpwm_generator_set_force_level(genHB, 0, true);
  mcpwm_generator_set_force_level(genLA, 1, true);
  mcpwm_generator_set_force_level(genLB, 1, true);
}

void enableBridgePWM() {
  mcpwm_generator_set_force_level(genHA, -1, true);
  mcpwm_generator_set_force_level(genLA, -1, true);
  mcpwm_generator_set_force_level(genHB, -1, true);
  mcpwm_generator_set_force_level(genLB, -1, true);
}

void setupLeg(mcpwm_oper_handle_t *oper, mcpwm_cmpr_handle_t *cmp,
              mcpwm_gen_handle_t *gH, mcpwm_gen_handle_t *gL,
              int pinH, int pinL, bool invertPhase) {
  mcpwm_operator_config_t ocfg = { .group_id = 0 };
  ESP_ERROR_CHECK(mcpwm_new_operator(&ocfg, oper));
  ESP_ERROR_CHECK(mcpwm_operator_connect_timer(*oper, timer));

  mcpwm_comparator_config_t ccfg = {};
  ccfg.flags.update_cmp_on_tez = true;
  ESP_ERROR_CHECK(mcpwm_new_comparator(*oper, &ccfg, cmp));

  mcpwm_generator_config_t ghcfg = { .gen_gpio_num = pinH };
  mcpwm_generator_config_t glcfg = { .gen_gpio_num = pinL };
  ESP_ERROR_CHECK(mcpwm_new_generator(*oper, &ghcfg, gH));
  ESP_ERROR_CHECK(mcpwm_new_generator(*oper, &glcfg, gL));

  ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(*gH,
    MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY,
      invertPhase ? MCPWM_GEN_ACTION_LOW : MCPWM_GEN_ACTION_HIGH)));
  ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(*gH,
    MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, *cmp,
      invertPhase ? MCPWM_GEN_ACTION_HIGH : MCPWM_GEN_ACTION_LOW)));

  mcpwm_dead_time_config_t dtH = { .posedge_delay_ticks = DEADTIME_TICKS };
  ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(*gH, *gH, &dtH));

  mcpwm_dead_time_config_t dtL = { .negedge_delay_ticks = DEADTIME_TICKS };
  dtL.flags.invert_output = true;
  ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(*gH, *gL, &dtL));
}

void setup() {
  Serial.begin(115200);

  mcpwm_timer_config_t tcfg = {};
  tcfg.group_id = 0;
  tcfg.clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT;
  tcfg.resolution_hz = TIMER_RES_HZ;
  tcfg.count_mode = MCPWM_TIMER_COUNT_MODE_UP;
  tcfg.period_ticks = TIMER_RES_HZ / current_freq;
  ESP_ERROR_CHECK(mcpwm_new_timer(&tcfg, &timer));

  mcpwm_oper_handle_t opA, opB;
  setupLeg(&opA, &cmpA, &genHA, &genLA, PIN_HIN_A, PIN_LIN_A, false);
  setupLeg(&opB, &cmpB, &genHB, &genLB, PIN_HIN_B, PIN_LIN_B, true);

  setBridgeOff();
  applyFrequency(current_freq);
  ESP_ERROR_CHECK(mcpwm_timer_enable(timer));
  ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP));
}

void loop() {
  uint32_t freq_hz = map(analogRead(PIN_POT_FREQ), 0, 4095, 400000, 800000);
  uint32_t on_us   = map(analogRead(PIN_POT_DUTY), 0, 4095, 30, 300);
  uint32_t bps     = map(analogRead(PIN_POT_BPS),  0, 4095, 20, 300);
  uint32_t period_us = 1000000UL / bps;

  if (abs((int32_t)freq_hz - (int32_t)current_freq) > 1000) {
    current_freq = freq_hz;
    applyFrequency(current_freq);
  }

  setPrechargeLowSides();
  delayMicroseconds(5);
  enableBridgePWM();
  delayMicroseconds(on_us);
  setBridgeOff();

  if (period_us > on_us + 5) {
    delayMicroseconds(period_us - on_us - 5);
  }
}