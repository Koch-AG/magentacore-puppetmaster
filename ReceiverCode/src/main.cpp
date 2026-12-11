#include <Magenta_lib.h>
#include <esp_now.h>
#include <WiFi.h>

#define BUTTON         0x1A
#define ROTARY_ENCODER 0x1B
#define ACC            0x1C
#define COLOR          0x2A

typedef struct remoteButtonData_t {
  bool button1;
  bool button2;
  bool button3;
  bool buttonC;
  bool buttonU;
  bool buttonR;
  bool buttonD;
  bool buttonL;
} remoteButtonData_t;
remoteButtonData_t remoteButtonData;

typedef struct remoteRotEncData_t {
  int RotEncLeft;
  int RotEncMiddle;
  int RotEncRight;
} remoteRotEncData_t;
remoteRotEncData_t remoteRotEncData;

typedef struct remoteAccData_t {
  int AccX;
  int AccY;
  int AccZ;
} remoteAccData_t;
remoteAccData_t remoteAccData;

typedef struct remoteColorData_t {
  byte red;
  byte green;
  byte blue;
  byte background_red;
  byte background_green;
  byte background_blue;
} remoteColorData_t;
remoteColorData_t remoteColorData;

// ======================
// Datenstruktur muss identisch zum Sender sein!
// ======================
typedef struct data_struct {
  uint8_t funktion;
  uint8_t length;
  uint8_t data[200];
  uint8_t checksum;
} data_struct;

data_struct incomingData;

uint8_t calculateChecksum(uint8_t funktion, uint8_t length, uint8_t *manfred)
{
  uint8_t checksum = 0;
  checksum+= funktion + length;
  for(int i = 0; i <= length; i++)
  {
    checksum += manfred[i];
  }
  return checksum;
}

void decodeProtocolButtonState(uint8_t *data) 
{
  remoteButtonData.buttonC = (incomingData.data[0] & 0x01? true : false);
  remoteButtonData.buttonU = (incomingData.data[0] & 0x02? true : false);
  remoteButtonData.buttonR = (incomingData.data[0] & 0x04? true : false);
  remoteButtonData.buttonD = (incomingData.data[0] & 0x08? true : false);
  remoteButtonData.buttonL = (incomingData.data[0] & 0x10? true : false);
  remoteButtonData.button2 = (incomingData.data[0] & 0x20? true : false);
  remoteButtonData.button1 = (incomingData.data[0] & 0x40? true : false);
  remoteButtonData.button3 = (incomingData.data[0] & 0x80? true : false);
}

void decodeProtocolRotEncState(uint8_t *data)
{
  remoteRotEncData.RotEncLeft   = *((int*) &incomingData.data[0]);
  remoteRotEncData.RotEncMiddle = *((int*) &incomingData.data[4]);
  remoteRotEncData.RotEncRight  = *((int*) &incomingData.data[8]);
}

void decodeProtocolAccValue(uint8_t *data)
{
  remoteAccData.AccX = *((float*) &incomingData.data[0]);
  remoteAccData.AccY = *((float*) &incomingData.data[4]);
  remoteAccData.AccZ = *((float*) &incomingData.data[8]);
}

void decodeProtocolConfigColor(uint8_t *data)
{
  remoteColorData.red              = *((byte*) &incomingData.data[0]);
  remoteColorData.green            = *((byte*) &incomingData.data[1]);
  remoteColorData.blue             = *((byte*) &incomingData.data[2]);
  remoteColorData.background_red   = *((byte*) &incomingData.data[3]);
  remoteColorData.background_green = *((byte*) &incomingData.data[4]);
  remoteColorData.background_blue  = *((byte*) &incomingData.data[5]);
}

// ======================
// Callback für Empfang
// ======================
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingDataBytes, int len) {
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));

  // printf("send Data:");
  // printf("cmd: %02x - data:", incomingData.funktion);
  // for(int i = 0; i <= 11; i++)
  // {
  //   printf(" 0x%02x", incomingData.data[i]);
  // }
  // printf(" checksum: %02x", incomingData.checksum);
  // printf("\n");


  if (calculateChecksum(incomingData.funktion, incomingData.length, &incomingData.data[0]) == incomingData.checksum)
  {
    switch (incomingData.funktion)
    {
      case BUTTON:
        decodeProtocolButtonState(&incomingData.data[0]);
      break;
      
      case ROTARY_ENCODER:
        decodeProtocolRotEncState(&incomingData.data[0]);
      break;

      case ACC:
        decodeProtocolAccValue(&incomingData.data[0]);
      break;

      case COLOR:
        decodeProtocolConfigColor(&incomingData.data[0]);
      break;
    }
    printf("Button: C: %02i  -  U: %02i  -  R: %02i  -  D:    %02i  -  L:    %02i  -  1:    %02i  -  2: %02i  -  3: %i\n", remoteButtonData.buttonC, remoteButtonData.button1, remoteButtonData.buttonR, remoteButtonData.buttonD, remoteButtonData.buttonL, remoteButtonData.button1, remoteButtonData.button2, remoteButtonData.button3);
    printf("Farbe : R: %02x  -  G: %02x  -  B: %02x  -  BG_r: %02x  -  BG_g: %02x  -  BG_b: %02x\n", remoteColorData.red, remoteColorData.green, remoteColorData.background_blue, remoteColorData.background_red, remoteColorData.background_green, remoteColorData.background_blue);
    printf("RotEnc: L: %02i  -  M: %02i  -  R: %02i\n", remoteRotEncData.RotEncLeft, remoteRotEncData.RotEncMiddle, remoteRotEncData.RotEncRight);
    // printf("Acc   : X: %02f  -  Y: %02f  0x28, 0x37, 0x2F, 0x05, 0x93, 0x24-  Z: %02f\n", remoteAccData.AccX, remoteAccData.AccY, remoteAccData.AccZ);
    printf("\n");
  }
  else{
    printf("!ERROR! Checksum incorrect!\n");
  }

  magentaobj.setColor(remoteColorData.red, remoteColorData.green, remoteColorData.background_blue, remoteColorData.background_red, remoteColorData.background_green, remoteColorData.background_blue);
  magentaobj.sample(0);
}

// ======================
// Setup
// ======================
void setup() {
  Serial.begin(115200);

  // Magenta-Hardware starten
  magentaobj.init();
  magentaobj.setSegmentAnzeige('R','E','C','V');

  // WiFi in STA-Modus
  WiFi.mode(WIFI_STA);

  // ESP-NOW initialisieren
  if (esp_now_init() != ESP_OK) {
    printf("Fehler bei ESP-NOW Init\n");
    return;
  }

  // Callback registrieren
  esp_now_register_recv_cb(OnDataRecv);

  printf("Empfänger bereit – wartet auf Daten...\n");
}

// ======================
// Loop
// ======================
void loop() {
  // Hier nichts nötig – alles passiert im Callback
}
