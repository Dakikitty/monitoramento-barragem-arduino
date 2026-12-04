# monitoramento-barragem-arduino
Maquete de barragem com Arduino Uno que monitora o nível da água, abre a comporta e aciona alertas de luz e som. Simulação no Tinkercad.

💧 Monitoramento do nível da água de uma barragem com Arduino
Como uma maquete pode perceber que a água está subindo e decidir quando abrir a comporta? Neste projeto de robótica, usei um sensor ultrassônico HC-SR04 posicionado acima do reservatório. Ele mede a distância até a superfície da água. Quanto mais a água sobe, menor é a distância medida.

O Arduino Uno usa essa leitura para controlar três LEDs, um servomotor que movimenta a comporta e um buzzer que emite o alerta sonoro.
Estado da maquete	Distância entre o sensor e a água	O que acontece

🟢 Seguro	Acima de 100 cm	O LED verde acende e a comporta fica fechada.

🟡 Atenção	Acima de 50 cm até 100 cm	O LED amarelo acende e o servo abre a comporta a 90°.

🔴 Emergência	50 cm ou menos	O LED vermelho acende, a comporta permanece aberta e o buzzer soa.



Experimente no Tinkercad. Comece com a distância em 120 cm. Reduza para 100 cm e observe o momento em que a comporta abre. Depois, chegue a 50 cm para ouvir o alarme. Esses limites foram escolhidos para a simulação e podem ser ajustados às dimensões da maquete.
