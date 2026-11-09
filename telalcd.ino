#include <Wire.h>
#include <LiquidCrystal_I2C.h>
const int COLUNAS = 20;
const int LINHAS = 4;
LiquidCrystal_I2C lcd(0x27, 20, 4);

const int pinoAtaque = 8;
const int pinoDefesa = 9;
int golsAtaque = 0;
int golsDefesa = 0;
int estadoAnteriorAtaque = HIGH;
int estadoAnteriorDefesa = HIGH;


void moldura(){ //Função responsável pela criação da moldura
  lcd.clear(); //Sempre limpa a tela inteira antes de inserir a moldura e escrever qualquer coisa
  for(int c = 0; c < COLUNAS; c++){ //Laço de repetição responsável pela criação da linha superior e da linha inferior
    lcd.setCursor(c, 0);
    lcd.print("-");
    lcd.setCursor(c, LINHAS - 1);
    lcd.print("-");
    // Da linha 8 até a linha 11 ele printa uma "-" na coluna c por toda a linha 0 (primeira linha) 
    //e por toda a linha 3 (última linha)
  }
  for (int l = 1; l < LINHAS - 1; l++){ //Laço de repetição responsável pela criação da coluna da esquereda e da direita
    //Difere um pouco do anterior, pois ele ignora a primeira linha e a última linha
    lcd.setCursor(0, l);
    lcd.print("|");
    lcd.setCursor(COLUNAS - 1, l);
    lcd.print("|");
    //Da linha 17 até a 20 ele print um "|" na linha l na coluna 0 e na coluna 19
    //Obs: Esses "|" ficam no meio entre a linha superior e a inferior
  }
}

void centralizar(String texto, int linha){ //Função usada para manter o texto centralizado
  int tamanho = texto.length(); 

  if (tamanho > COLUNAS - 2){ //Se o texto for maior que oq cabe dentro da moldura ele ignora o que não cabe
    texto = texto.substring(0, COLUNAS - 2);
    tamanho = COLUNAS - 2;
  }
  int coluna = (COLUNAS - tamanho)/2;
  lcd.setCursor(coluna, linha);
  lcd.print(texto);
}

void abertura(){ //Função para chamar a abertura com o nome do projeto
  moldura();
  centralizar("Penalidade", 1);
  centralizar("MaCInMa", 2);
  delay(3000);

  for (int i = 3; i >= 1; i--){ //Contagem regressiva para o início do jogo
    moldura();
    centralizar("COMECA EM:", 1);
    centralizar(String(i), 2); //Vai diminuindo os segundos que aparecem na tela
    delay(1000);
  }
  moldura();
  centralizar("E COMEECAAA", 1);
  centralizar("O JOGO!!!", 2);
}

void mostrarPlacar(){ //Função pra mostrar o placar atual do jogo. Sempre começa em 0x0
  moldura();
  centralizar("Placar:", 1);
  centralizar(String(golsAtaque) + " x " + String(golsDefesa), 2);
}

void setup(){
  lcd.init(); //Inicia o lcd
  lcd.backlight(); //Acende o backlight do lcd

  pinMode(pinoAtaque, INPUT_PULLUP); 
  pinMode(pinoDefesa, INPUT_PULLUP);

  //Linhas 74 e 75 definem os pinos dos botoes

  abertura(); //Chama a função de mostrar os textos de abertura
  delay(2000);
  mostrarPlacar();//Mostra o placar 0x0
}

void loop(){
  int estadoAtaque = digitalRead(pinoAtaque); 
  int estadoDefesa = digitalRead(pinoDefesa);

  //Linhas 85 e 86 verificam o estado atual do botão (pressionado ou solto)

  if (estadoAnteriorAtaque == HIGH && estadoAtaque == LOW){ //Essa condição impede que o botão fique segurado e conte como varios cliques
    golsAtaque++;
    mostrarPlacar();
  }
  if (estadoAnteriorDefesa == HIGH && estadoDefesa == LOW){
    golsDefesa++;
    mostrarPlacar();
  }

  estadoAnteriorAtaque = estadoAtaque;
  estadoAnteriorDefesa = estadoDefesa;

  delay(20);
}