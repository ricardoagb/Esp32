E0-T01: Tensões da placa (alimentação por USB, sem carga externa)
Instrumento: Minipa ET-1002, escala DCV 20 V
3V3:  3.28V   (esperado 3,2 a 3,4 V)
5V:  5.06 V   (esperado 4,7 a 5,2 V)
Porta USB usada: TTL (CH340)
Status: PASS

E0-T02: Depuração com GDB/OpenOCD (porta OTG)
Procedimento: openocd -f board/esp32s3-builtin.cfg; idf.py gdb; hb baseline_info_print
Resultado esperado: parar em baseline_info_print, mostrar bt e variável local.
Resultado obtido: parada em baseline_info.c:30; bt com 4 frames; reason = ESP_RST_SW.
Status: PASS
