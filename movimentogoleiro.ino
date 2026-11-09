#include <Servo.h> //Inserindo a biblioteca do servo motor
Servo goleiro; //Definindo o servo
const int pinoGoleiro = 9; //Pino do servo
const int joyGoleiro = A0; //Pino do joystick (Usaremos um único eixo)

void setup() {
  Serial.begin(9600);
  goleiro.attach(pinoGoleiro) // .attach é uma função da biblioteca do servo para ligar o objeto ao pino
}

void loop() {
  int posGoleiro = analogRead(joyGoleiro); //Lê a posição do joystick (Sinal entre 0 e 1023)
  int angulo = map(posGoleiro, 0, 1023, 0, 180); // Define o angulo fazendo um mapeamento tranformando uma variação de 0 a 1023 de 0 a 180 
  goleiro.write(angulo); //Escreve a posição que o servo deve estar com base na posição do joystick

}
