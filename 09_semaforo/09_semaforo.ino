// Semáforo de carros e pedestres como máquina de estados, sem delay().
// Estados: 0 SIGA, 1 ATENÇÃO, 2 PARE, 3 LIMPEZA (vermelho dos pedestres piscando).

int redLedCar = 12;
int yellowLedCar = 10;
int greenLedCar = 11;
int greenLedPed = 9;
int redLedPed = 8;
int estado = 0;
unsigned long ultimaTroca = 0;
unsigned long ultimaTrocaPisca = 0;
bool statusPisca = true;

void setup() {
    pinMode(redLedCar, OUTPUT);
    pinMode(yellowLedCar, OUTPUT);
    pinMode(greenLedCar, OUTPUT);
    pinMode(greenLedPed, OUTPUT);
    pinMode(redLedPed, OUTPUT);
    digitalWrite(redLedCar, LOW);
    digitalWrite(yellowLedCar, LOW);
    digitalWrite(greenLedCar, HIGH);
    digitalWrite(greenLedPed, LOW);
    digitalWrite(redLedPed, HIGH);
    ultimaTroca = millis();
}

void loop() {
    unsigned long millisAtual = millis();
    if (estado == 0 && millisAtual - ultimaTroca >= 3000){
        digitalWrite(redLedCar, LOW);
        digitalWrite(yellowLedCar, HIGH);
        digitalWrite(greenLedCar, LOW);
        digitalWrite(greenLedPed, LOW);
        digitalWrite(redLedPed, HIGH);
        estado++;
        ultimaTroca = millisAtual;
    }
    if (estado == 1 && millisAtual - ultimaTroca >= 2000){
        digitalWrite(redLedCar, HIGH);
        digitalWrite(yellowLedCar, LOW);
        digitalWrite(greenLedCar, LOW);
        digitalWrite(greenLedPed, HIGH);
        digitalWrite(redLedPed, LOW);
        estado++;
        ultimaTroca = millisAtual;
    }
    if (estado == 2 && millisAtual - ultimaTroca >= 3000){
        digitalWrite(redLedCar, HIGH);
        digitalWrite(yellowLedCar, LOW);
        digitalWrite(greenLedCar, LOW);
        digitalWrite(greenLedPed, LOW);
        digitalWrite(redLedPed, HIGH);
        estado++;
        ultimaTroca = millisAtual;

    }
    if (estado == 3 && millisAtual - ultimaTroca >= 2000){
        digitalWrite(redLedCar, LOW);
        digitalWrite(yellowLedCar, LOW);
        digitalWrite(greenLedCar, HIGH);
        digitalWrite(greenLedPed, LOW);
        digitalWrite(redLedPed, HIGH);
        estado = 0;
        ultimaTroca = millisAtual;
    }
    if (estado == 3 && millisAtual - ultimaTrocaPisca >= 200) {
        digitalWrite(redLedPed, statusPisca);
        statusPisca = !statusPisca;
        ultimaTrocaPisca = millisAtual;
    }
}
