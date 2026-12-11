# 09 · Semáforo de carros e pedestres

Semáforo com 5 LEDs (3 para carros, 2 para pedestres) feito como **máquina de estados**, sem `delay()`. O `loop()` fica livre, pronto para receber um botão de pedestre.

## Ligações

| LED | Pino |
|---|---|
| Carros · vermelho | 12 |
| Carros · verde | 11 |
| Carros · amarelo | 10 |
| Pedestres · verde | 9 |
| Pedestres · vermelho | 8 |

Cada LED com seu resistor em série até o GND.

## Tabela de estados

| | 0 · SIGA | 1 · ATENÇÃO | 2 · PARE | 3 · LIMPEZA |
|---|---|---|---|---|
| Carros verde | ON | OFF | OFF | OFF |
| Carros amarelo | OFF | ON | OFF | OFF |
| Carros vermelho | OFF | OFF | ON | ON |
| Pedestres verde | OFF | OFF | ON | OFF |
| Pedestres vermelho | ON | ON | OFF | piscando (200 ms) |
| Duração | 3 s | 2 s | 3 s | 2 s |
| Próximo estado | 1 | 2 | 3 | 0 |

## Pseudocódigo

```
SE estado é 0 E (millisAtual − ultimaTroca) ≥ 3000:
    acende os LEDs de ATENÇÃO; estado = 1; ultimaTroca = millisAtual
SE estado é 1 E (millisAtual − ultimaTroca) ≥ 2000:
    acende os LEDs de PARE; estado = 2; ultimaTroca = millisAtual
SE estado é 2 E (millisAtual − ultimaTroca) ≥ 3000:
    acende os LEDs de LIMPEZA; estado = 3; ultimaTroca = millisAtual
SE estado é 3 E (millisAtual − ultimaTroca) ≥ 2000:
    acende os LEDs de SIGA; estado = 0; ultimaTroca = millisAtual
SE estado é 3 E (millisAtual − ultimaTrocaPisca) ≥ 200:
    inverte o vermelho dos pedestres; ultimaTrocaPisca = millisAtual
```

## Decisões e erros encontrados

- **Segurança:** no amarelo dos carros, o pedestre precisa ver vermelho (na primeira versão, os dois LEDs de pedestre ficavam apagados).
- **Fase de limpeza:** o vermelho dos pedestres pisca antes de os carros receberem o verde, para quem ainda está atravessando.
- **`delay()` → `millis()`:** a versão com `delay()` deixava o Arduino "cego" durante o ciclo inteiro. A máquina de estados permite adicionar um botão depois.
- **`ultimaTroca = millis()` no `setup()`**, e não `= 0`: a primeira fase dura o tempo certo mesmo que o `setup()` demore.
- **Pisca com relógio próprio:** usar `ultimaTroca` (a do semáforo) no `if` do pisca fazia o LED inverter milhares de vezes por segundo e parecer aceso fraco. O pisca precisa da sua própria variável, `ultimaTrocaPisca`.
- **`estado = estado++` não funciona em C++:** o estado não muda. Use `estado++` ou `estado = 1`.

## Próximos passos

- Botão de pedestre (entrada digital, pull-up, debounce).
- Preparar `statusPisca` e `ultimaTrocaPisca` ao entrar no estado 3, para o pisca não depender de a duração dar um número par de inversões.
