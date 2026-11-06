#include <Arduino.h>
#include <WiFi.h>
#include <ezTime.h>

// Prototipo das funções
void conexaoWifi();
void reconexaoWifi();
void exibicaoMsg();
String classificaMes();
String classificaDia();

const char *SSID = "SENAI EDUCACIONAL";
const char *SENHA = "info@134";

const unsigned long tempoConexao = 10000;
const unsigned long tempoReconexao = 10000;

int diasRestantes;

Timezone sp;

void setup()
{
  Serial.begin(115200);
  // conexão wifi

  conexaoWifi();

  waitForSync();

  sp.setLocation("America/Sao_Paulo");

  int Ano = sp.dayOfYear();
  int totalDias = 365;
  diasRestantes = totalDias - Ano;
  exibicaoMsg();

  // Serial.println(sp.dateTime("d/m/Y H:i:s")); // padrao pra dia mes ano, e horas minutos e segundos

  // l -> dia da semana por extenso(monday)
  // D -> dia da semana abreviado(mon)
  // F -> nome completo do mes(November)
  // M -> nome abreviado do mes(Nov)
  // a/A -> am/pm || manhã ou tarde
  // T -> sigla do fuso (BRT)
  // z -> dia do ano (0-365)

  // funções que retornam coisas especificas

  // Serial.println(sp.minute()); || formato em minutos
  // Serial.println(sp.second()); || formato em segundos
  // Serial.println(sp.hour()); || formato em hora // pode pegar em formato de 11 horas ou 23 horas
  // Serial.println(sp.hourFormat12()); || formato em 12 horas
  // Serial.println(sp.day()); || formato em dia
  // Serial.println(sp;month()); || formato em mês
  // Serial.println(sp.year()); || formato em ano
  // Serial.println(sp.isAM()); || formato pra verificar se é manhã
  // Serial.println(sp.isPM()); || formato pra verificar se é tarde
}

void loop()
{
  reconexaoWifi();
}

void conexaoWifi()
{
  // conexão wifi
  Serial.printf("Conectando ao wifi: %s", SSID); // permite que misture texto com valor de variaveis|| %s substitui o valor pelo oque ta depois da virgula

  WiFi.begin(SSID, SENHA); // ele vai iniciar o wifi da placa, e vai conectar na rede

  unsigned long tempoWifi = millis();

  // codigo pra esperar conectar
  while (WiFi.status() != WL_CONNECTED && millis() - tempoWifi < tempoConexao)
  {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("Wifi Conectado Com Sucesso!");
    Serial.print("Endereço De IP: ");
    Serial.println(WiFi.localIP());
  }
  else
  {
    Serial.println("Falha Ao Se Conectar");
  }
}

void reconexaoWifi()
{
  unsigned long tempoAtual = millis();
  unsigned long tempoUltimaConexao = 0;

  if (tempoAtual - tempoUltimaConexao > tempoReconexao)
  {
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("Conexão Wifi Perdida");
      conexaoWifi();
    }
    tempoUltimaConexao = tempoAtual;
  }
}

void exibicaoMsg()
{
  String mes = sp.dateTime("F");
  String dia = sp.dateTime("l");
  int converte = sp.dateTime("m").toInt();



  if (mes == "November")
  {
    mes = "Novembro";
  }

  if (dia == "Friday")
  {
    dia = "Sexta-feira";
  }
  

  Serial.printf("Hoje é ");
  Serial.print(sp.dateTime("d"));
  Serial.printf(" de ");
  Serial.print(converte);
  Serial.printf(" de ");
  Serial.print(sp.dateTime("Y, "));
  Serial.print(dia);
  Serial.printf(" e faltam %i dias para o ano novo.", diasRestantes);
}


String classificaMes(int mes){
  //                        0           1           2         3       4         5       6         7         8         9           10            11
  const String meses[] = {"Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho", "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};

  return meses[mes - 1];

}
String classificaDia(){
  const String diasDaSemana[] = {"domingo", "segunda-feira", "terça-feira", "quarta-feira", "quinta-feira", "sábado"};
  return diasDaSemana[sp.weekday()-1]; 
}