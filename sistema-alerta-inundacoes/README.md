# Sistema de Alerta para Inundações com Arduino

![Capa do projeto com o reservatório, o sensor ultrassônico, a comporta e a central de monitoramento](./assets/Sistema_Alerta_Inundacoes_GitHub.png)

Projeto educacional de robótica que simula o monitoramento do nível da água em uma barragem. Um Arduino Uno lê um sensor ultrassônico e aciona LEDs, um servomotor e um buzzer para demonstrar três estados de operação em uma maquete.

## Como funciona

O sensor HC-SR04 fica acima do reservatório, apontado para a superfície. **Quanto mais a água sobe, menor é a distância medida pelo sensor.** O Arduino usa essa distância para selecionar o estado e comandar a comporta.

| Estado | Distância do sensor até a água | LED ativo | Comporta | Buzzer |
| --- | --- | --- | --- | --- |
| 🟢 Seguro | Acima de 100 cm | Verde | Fechada (0°) | Desligado |
| 🟡 Atenção | Acima de 50 cm até 100 cm | Amarelo | Aberta (90°) | Desligado |
| 🔴 Emergência | 50 cm ou menos | Vermelho | Aberta (90°) | Ligado (1.000 Hz) |

Os ângulos da tabela são os comandos enviados ao servo. Os limites de 100 cm e 50 cm são os valores do código fornecido e podem ser calibrados para as dimensões da maquete.

### 🟢 Fase 1 · Nível seguro

O LED verde indica operação normal. O servo mantém a comporta fechada e o buzzer fica desligado.

![Fase verde com água em nível baixo, LED verde aceso e comporta fechada](./assets/Fase_1_Nivel_Seguro.png)

### 🟡 Fase 2 · Estado de atenção

O LED amarelo acende e o servo abre a comporta para a água escoar pelo canal. O buzzer continua desligado.

![Fase amarela com a água no limite de atenção, LED amarelo aceso e comporta aberta](./assets/Fase_2_Estado_de_Alerta.png)

### 🔴 Fase 3 · Emergência

O LED vermelho e o buzzer sinalizam uma evacuação simulada na maquete. O servo mantém a mesma posição aberta da fase amarela.

![Fase vermelha com nível crítico, LED vermelho aceso, buzzer ativo e comporta aberta](./assets/Fase_3_Nivel_Critico.png)

## Componentes e ligações

- 1 Arduino Uno e 1 protoboard
- 1 sensor ultrassônico HC-SR04
- 1 microservo para a comporta
- 3 LEDs (verde, amarelo e vermelho) e 3 resistores, um em série com cada LED
- 1 buzzer passivo e fios jumper

| Componente | Conexão no Arduino Uno |
| --- | --- |
| LED verde | D2 |
| LED amarelo | D3 |
| LED vermelho | D4 |
| HC-SR04 · TRIG | D5 |
| HC-SR04 · ECHO | D6 |
| HC-SR04 · VCC e GND | 5 V e GND |
| Servo · sinal | D9 |
| Buzzer · sinal | A0 |

O esquema da montagem mostra as conexões de alimentação e terra junto com os pinos de sinal.

![Circuito no Tinkercad com Arduino Uno, HC-SR04, servo, três LEDs e buzzer](./assets/circuito-tinkercad.png)

## Como testar

1. Abra o sketch [AlertaInundacoes.ino](./AlertaInundacoes/AlertaInundacoes.ino) na Arduino IDE e confira se a biblioteca `Servo` está instalada.
2. Selecione a placa **Arduino Uno** e a porta correspondente. Envie o código e abra o **Monitor Serial a 9600 baud**.
3. No Tinkercad, varie a distância simulada. Teste **120 cm**, **75 cm** e **35 cm** para passar pelos três estados. Em **100 cm** o estado deve ser amarelo e em **50 cm**, vermelho.
4. Na maquete, meça a distância do sensor até a água nas alturas que devem disparar cada alerta. Ajuste `LimiteAmarelo` e `LimiteVermelho` com essas medidas, mantendo `LimiteVermelho` menor que `LimiteAmarelo`.

O Monitor Serial exibe a distância medida e o estado selecionado. Se o sensor ficar sem eco, o código registra uma mensagem de erro e mantém as saídas no último estado até receber uma leitura válida.
