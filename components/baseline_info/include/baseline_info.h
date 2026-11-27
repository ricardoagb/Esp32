#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Imprime no log as informacoes de baseline do firmware:
 * versao, reset reason, heap livre e tamanho da PSRAM.
 * O nivel de detalhe depende de CONFIG_BASELINE_VERBOSE.
 */
void baseline_info_print(void);

#ifdef __cplusplus
}
#endif
