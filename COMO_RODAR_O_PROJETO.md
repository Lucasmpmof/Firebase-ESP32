# Como rodar este projeto

Este projeto e um estudo com ESP32, PlatformIO, Firebase Realtime Database e sensor DHT22. Ele pode ser testado em uma placa ESP32 real ou no simulador Wokwi.

No codigo atual, o ESP32:

- conecta no Wi-Fi;
- autentica no Firebase;
- acessa o Firebase Realtime Database;
- le o caminho `/sistemas/alertas/alerta_1`;
- mostra o valor recebido no Monitor Serial.

## 1. O que voce precisa instalar

Antes de rodar, instale:

- Visual Studio Code;
- extensao PlatformIO IDE no VS Code;
- Git, caso queira clonar ou versionar o projeto;
- driver USB da sua placa ESP32, se for usar placa fisica.

Se quiser testar pelo simulador, tambem use:

- extensao Wokwi para VS Code, ou a integracao do Wokwi com PlatformIO.

## 2. Abrindo o projeto

1. Abra o VS Code.
2. Va em `File > Open Folder`.
3. Selecione a pasta deste projeto:

```text
Projeto estudos Firebase
```

4. Aguarde o PlatformIO carregar o ambiente.

O arquivo principal do projeto fica em:

```text
src/main.cpp
```

As configuracoes do PlatformIO ficam em:

```text
platformio.ini
```

## 3. Bibliotecas usadas

As bibliotecas do projeto ja estao declaradas no `platformio.ini`:

```ini
lib_deps =
    mobizt/FirebaseClient@^2.2.10
    bblanchon/ArduinoJson@^7.2.2
    marcoschwartz/LiquidCrystal_I2C@^1.1.4
    adafruit/DHT sensor library@^1.4.7
```

Quando o projeto for compilado pela primeira vez, o PlatformIO baixa essas bibliotecas automaticamente.

## 4. Configurando o Wi-Fi

No arquivo `src/main.cpp`, procure esta parte:

```cpp
#define WIFI_SSID      "Wokwi-GUEST"
#define WIFI_PASSWORD  ""
```

Para rodar no Wokwi, deixe assim:

```cpp
#define WIFI_SSID      "Wokwi-GUEST"
#define WIFI_PASSWORD  ""
```

Para rodar em uma placa ESP32 real, troque pelo nome e senha da sua rede:

```cpp
#define WIFI_SSID      "NomeDaSuaRede"
#define WIFI_PASSWORD  "SenhaDaSuaRede"
```

## 5. Configurando o Firebase

No arquivo `src/main.cpp`, procure:

```cpp
#define API_KEY "SUA_API_KEY"
#define DATABASE_URL "https://seu-projeto-default-rtdb.firebaseio.com/"
```

Neste projeto ja existe uma API Key e uma URL configuradas. Para criar sua propria aplicacao, o ideal e criar um novo projeto no Firebase e trocar esses valores pelos dados do seu projeto.

Passos basicos no Firebase:

1. Acesse o Firebase Console.
2. Crie um projeto ou abra um projeto existente.
3. Crie um app Web dentro do projeto.
4. Copie a `apiKey` para `API_KEY`.
5. Ative o Realtime Database.
6. Copie a URL do banco para `DATABASE_URL`.

A URL normalmente tem este formato:

```text
https://nome-do-projeto-default-rtdb.firebaseio.com/
```

## 6. Criando dados para teste no Realtime Database

O codigo atual le este caminho:

```text
/sistemas/alertas/alerta_1
```

No Firebase Realtime Database, crie uma estrutura parecida com esta:

```json
{
  "sistemas": {
    "alertas": {
      "alerta_1": "ligado"
    }
  }
}
```

Depois de rodar o ESP32, altere o valor de `alerta_1` no Firebase para testar:

```json
"desligado"
```

ou:

```json
"teste"
```

O valor deve aparecer no Monitor Serial.

## 7. Rodando no Wokwi

Este projeto possui os arquivos:

```text
wokwi.toml
diagram.json
```

O `diagram.json` ja contem:

- uma placa ESP32 DevKit;
- um sensor DHT22;
- ligacao do DHT22 no pino `33`;
- conexao com o Monitor Serial.

Para testar no Wokwi:

1. Abra o projeto no VS Code.
2. Compile o projeto pelo PlatformIO.
3. Inicie a simulacao pelo Wokwi.
4. Abra o Monitor Serial.

O arquivo `wokwi.toml` aponta para o firmware gerado pelo PlatformIO:

```toml
firmware = '.pio\build\esp32dev\firmware.bin'
elf = '.pio\build\esp32dev\firmware.elf'
```

Por isso, compile antes de iniciar a simulacao.

## 8. Compilando pelo PlatformIO

No VS Code, voce pode usar os botoes do PlatformIO:

- `Build` para compilar;
- `Upload` para gravar na placa;
- `Monitor` para abrir o Monitor Serial.

Tambem da para usar o terminal dentro da pasta do projeto:

```bash
pio run
```

Para enviar para uma placa ESP32 conectada por USB:

```bash
pio run --target upload
```

Para abrir o Monitor Serial:

```bash
pio device monitor
```

Se precisar definir a velocidade do Monitor Serial, use:

```bash
pio device monitor --baud 115200
```

## 9. Testando o funcionamento

Quando tudo estiver correto, o Monitor Serial deve mostrar mensagens parecidas com:

```text
Conectando ao WiFi...
WiFi conectado.
ALerta ACIONADO: ligado
```

Se voce alterar o valor no Firebase, o ESP32 deve ler novamente depois de alguns segundos.

## 10. Onde modificar para criar suas proprias aulas

A ideia do template e deixar a infraestrutura pronta e modificar apenas a funcao:

```cpp
void lesson()
```

No codigo atual, ela faz uma leitura do Firebase:

```cpp
Database.get(client, "/sistemas/alertas/alerta_1", AlertaCallBack, false, "Alerta_1");
```

Para ler outro caminho, altere:

```cpp
"/sistemas/alertas/alerta_1"
```

Exemplo:

```cpp
Database.get(client, "/minhaAplicacao/status", AlertaCallBack, false, "status");
```

Voce tambem pode criar novos callbacks para tratar tipos diferentes de dados, como numero, texto, booleano ou JSON.

## 11. Usando o sensor DHT22

O sensor DHT22 esta configurado assim:

```cpp
#define DHTPIN 33
#define DHTTYPE DHT22
```

Para ler temperatura e umidade, voce pode usar:

```cpp
float temperatura = dht.readTemperature();
float umidade = dht.readHumidity();
```

Um exemplo de uso dentro da `lesson()`:

```cpp
float temperatura = dht.readTemperature();
float umidade = dht.readHumidity();

Serial.print("Temperatura: ");
Serial.println(temperatura);

Serial.print("Umidade: ");
Serial.println(umidade);
```

Depois, voce pode enviar esses valores para o Firebase usando os metodos da biblioteca FirebaseClient.

## 12. Problemas comuns

### O Wi-Fi nao conecta

- No Wokwi, use `Wokwi-GUEST` sem senha.
- Na placa real, confira se o nome e a senha da rede estao corretos.
- Redes 5 GHz podem nao funcionar no ESP32 comum; use uma rede 2.4 GHz.

### O Firebase nao responde

- Confira se `API_KEY` esta correta.
- Confira se `DATABASE_URL` termina com `/`.
- Confira se o Realtime Database esta ativado.
- Confira as regras de acesso do banco.

### O Monitor Serial mostra erro de permissao

Verifique as regras do Realtime Database. Para testes, voce pode liberar temporariamente o acesso, mas em projetos reais use regras seguras.

Exemplo apenas para teste:

```json
{
  "rules": {
    ".read": true,
    ".write": true
  }
}
```

Nao use regras abertas em aplicacoes reais.

### O Wokwi nao inicia

- Compile primeiro com `pio run`.
- Confira se os arquivos `.pio\build\esp32dev\firmware.bin` e `.pio\build\esp32dev\firmware.elf` foram gerados.
- Confira se o ambiente do `platformio.ini` se chama `esp32dev`.

## 13. Cuidados importantes

- Evite publicar chaves reais de projetos Firebase em repositorios publicos.
- Para estudos, tudo bem deixar configuracoes simples.
- Para projetos reais, use regras de seguranca, autenticacao adequada e proteja dados sensiveis.
- Separe a parte fixa do template da parte que muda em cada aula.

## 14. Resumo rapido

Para rodar:

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

Para testar no Wokwi:

1. Compile com `pio run`.
2. Abra a simulacao.
3. Veja o Monitor Serial.
4. Altere `/sistemas/alertas/alerta_1` no Firebase.
5. Confira o valor chegando no ESP32.

