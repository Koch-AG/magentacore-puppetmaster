#include <Magenta_lib.h>
#include <esp_now.h>
#include <WiFi.h>

#define COLOR   1
#define BGCOLOR 2

#define PURPLE  1
#define BLUE    2
#define RED     3
#define GREEN   4
#define WHITE   5

#define NORA  1
#define REMO  2

#define ACC 1

#define SERVO1  1
#define SERVO2  2

#define HIGH  1
#define LOW   2

#define PEEPHIGH  0
#define PEEPLOW   1

int CounterBTN = 0;
int CounterRE  = 0;
int CounterACC = 0;

int potentiometer_last0 = 0;
int potentiometer_last1 = 0;
int potentiometer_last2 = 0;

int button_last1 = 0;
int button_last2 = 0;
int button_last3 = 0;
int button_lastU = 0;
int button_lastR = 0;
int button_lastD = 0;
int button_lastL = 0;
int button_lastC = 0;

int r     = 140;
int g     = 0;
int b     = 170;
int BGC_r = 40;
int BGC_g = 0;
int BGC_b = 80;

int change = 1;
int color = 1;
int segment = 1;
int acc = 0;
int servo = 1;
int buzzer = 1;

int move = 0;
int grad1 = 0;
int grad2 = 0;

char SA1;
char SA2;
char SA3;
char SA4;

int SAM;

typedef struct data_struct 
{
  uint8_t funktion;
  uint8_t length;
  uint8_t data[200];
  uint8_t checksum;
} data_struct;
data_struct sendData;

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

void createProtocolButtonState(bool button1, bool button2, bool button3, bool buttonC,
                               bool buttonU, bool buttonR, bool buttonD, bool buttonL)
{
  sendData.funktion = 0x1A;
  sendData.length   = 1;
  sendData.data[0]  = 0;
  sendData.data[0] |= (buttonC ? 0x01 : 0);
  sendData.data[0] |= (buttonU ? 0x02 : 0);
  sendData.data[0] |= (buttonR ? 0x04 : 0);
  sendData.data[0] |= (buttonD ? 0x08 : 0);
  sendData.data[0] |= (buttonL ? 0x10 : 0);
  sendData.data[0] |= (button2 ? 0x20 : 0);
  sendData.data[0] |= (button1 ? 0x40 : 0);
  sendData.data[0] |= (button3 ? 0x80 : 0);
  sendData.checksum = calculateChecksum(sendData.funktion, sendData.length, &sendData.data[0]);
}

void createProtocolRotEncState(int RotEncLeft, int RotEncMiddle, int RotEncRight)
{
  sendData.funktion = 0x1B;
  sendData.length = 12;
  *((int*) &sendData.data[0]) = RotEncLeft;
  *((int*) &sendData.data[4]) = RotEncMiddle;
  *((int*) &sendData.data[8]) = RotEncRight;
  sendData.checksum = calculateChecksum(sendData.funktion, sendData.length, &sendData.data[0]);
}

void createProtocolAccValue(float x, float y, float z)
{
  sendData.funktion = 0x1C;
  sendData.length = 12;
  *((float*) &sendData.data[0]) = x;
  *((float*) &sendData.data[4]) = y;
  *((float*) &sendData.data[8]) = z;
  sendData.checksum = calculateChecksum(sendData.funktion, sendData.length, &sendData.data[0]);
}

void createProtocolConfigColor(byte red, byte green, byte blue, byte background_red, byte background_green, byte background_blue)
{
 sendData.funktion = 0x2A;
 sendData.length = 6;
 *((byte*) &sendData.data[0]) = red;
 *((byte*) &sendData.data[1]) = green;
 *((byte*) &sendData.data[2]) = blue;
 *((byte*) &sendData.data[3]) = background_red;
 *((byte*) &sendData.data[4]) = background_green;
 *((byte*) &sendData.data[5]) = background_blue;
 sendData.checksum = calculateChecksum(sendData.funktion, sendData.length, &sendData.data[0]);
}

void createPrtotcolSet14Seg()
{
  
}

void Test()
{
  uint8_t bob[200];
  float xly = 3.141592;
  float yly = 4.234;
  float zly = 2.657;
  // *((float*) &bob[0]) = magentaobj.accelerometer_x;
  // *((float*) &bob[4]) = magentaobj.accelerometer_y;
  // *((float*) &bob[8]) = magentaobj.accelerometer_z;
  *((float*) &bob[0]) = xly;
  *((float*) &bob[4]) = yly;
  *((float*) &bob[8]) = zly;
  // printf("ACC: ");
  // for(int i = 0; i <= 3; i++)
  // {
  //   printf(" - xlx: 0x%02x", bob[i]);
  // }
  // for(int i = 4; i <= 7; i++)
  // {
  //   printf(" - yly: 0x%02x", bob[i]);
  // }
  // for(int i = 8; i <= 11; i++)
  // {
  //   printf(" - zly: 0x%02x", bob[i]);
  // }
  printf("ACC: x:0x%02x - y:0x%02x - z:0x%02x", xly, yly, zly);
  printf("\n");

  float x;
  float y;
  float z;
  x = *((float*) &bob[0]);
  y = *((float*) &bob[4]);
  z = *((float*) &bob[8]);
  printf("acc: x:0x%02x - y:0x%02x - z:0x%02x\n", x, y, z);
  printf("\n");

  printf("ACC: x:0x%f - y:0x%f - z:0x%f", xly, yly, zly);
  printf("\n");
  printf("acc: x:0x%f - y:0x%f - z:0x%f\n", x, y, z);
  printf("\n");
}


// Empfänger-MAC-Adresse (anpassen!)
uint8_t peerAddress1[] = {0x28, 0x37, 0x2F, 0x05, 0x93, 0x24};
uint8_t broadcastAdress1[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
esp_now_peer_info_t peerInfo;

// ======================
// Callback für Sendestatus
// ======================
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  // printf("Sendestatus: \n");
  // printf(status == ESP_NOW_SEND_SUCCESS ? "Erfolg\n" : "Fehler\n");
}

void setup()
{
  Serial.begin(115200);
  magentaobj.init();
  magentaobj.setSegmentAnzeige('!', '!', '!', '!');
  WiFi.mode(WIFI_STA);

  // --- ESP-NOW Init ---
  if (esp_now_init() != ESP_OK) {
    printf("Fehler bei ESP-NOW Init\n");
    return;
  }
  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, peerAddress1, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    printf("Fehler beim Hinzufügen des Peers\n");
    return;
  }

  printf("Sender bereit\n");
}

void ChangeColor()
{
  switch (change)
  {
  case COLOR:
    // printf("->color\n");

    if(magentaobj.potentiometer_0 != potentiometer_last0 && magentaobj.potentiometer_0 >= potentiometer_last0)
    {
      r = r + 10;
      if (r >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        r = 250;
      }
      potentiometer_last0 = magentaobj.potentiometer_0;
    }

    if(magentaobj.potentiometer_0 != potentiometer_last0 && magentaobj.potentiometer_0 <= potentiometer_last0)
    {
      r = r - 10;
      if (r <= 0)
      {
        buzzer = LOW;
        // Buzzer();
        r = 0;
      }
      potentiometer_last0 = magentaobj.potentiometer_0;
    }

    if(magentaobj.potentiometer_1 != potentiometer_last1 && magentaobj.potentiometer_1 >= potentiometer_last1)
    {
      g = g + 10;
      if (g >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        g = 250;
      }
      potentiometer_last1 = magentaobj.potentiometer_1;
    }

    if(magentaobj.potentiometer_1 != potentiometer_last1 && magentaobj.potentiometer_1 <= potentiometer_last1)
    {
      g = g - 10;
      if (g <= 0)
      {
        buzzer = LOW;
        // Buzzer();
        g = 0;
      }
      potentiometer_last1 = magentaobj.potentiometer_1;
    }

    if(magentaobj.potentiometer_2 != potentiometer_last2 && magentaobj.potentiometer_2 >= potentiometer_last2)
    {
      b = b + 10;
      if (b >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        b = 250;
      }
      potentiometer_last2 = magentaobj.potentiometer_2;
    }

    if(magentaobj.potentiometer_2 != potentiometer_last2 && magentaobj.potentiometer_2 <= potentiometer_last2)
    {
        buzzer = LOW;
        // Buzzer();
      b = b - 10;
      if (b <= 0)
      {
        b = 0;
      }
      potentiometer_last2 = magentaobj.potentiometer_2;
    }

  break;

  case BGCOLOR:
  // printf("->bgcolor\n");
    if(magentaobj.potentiometer_0 != potentiometer_last0 && magentaobj.potentiometer_0 >= potentiometer_last0)
    {
      BGC_r = BGC_r + 10;
      if (BGC_r >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        BGC_r = 250;
      }
      potentiometer_last0 = magentaobj.potentiometer_0;
    }

    if(magentaobj.potentiometer_0 != potentiometer_last0 && magentaobj.potentiometer_0 <= potentiometer_last0)
    {
      BGC_r = BGC_r - 10;
      if (BGC_r <= 0)
      {
        buzzer = LOW;
        // Buzzer();
        BGC_r = 0;
      }
      potentiometer_last0 = magentaobj.potentiometer_0;
    }

    if(magentaobj.potentiometer_1 != potentiometer_last1 && magentaobj.potentiometer_1 >= potentiometer_last1)
    {
      BGC_g = BGC_g + 10;
      if (BGC_g >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        BGC_g = 250;
      }
      potentiometer_last1 = magentaobj.potentiometer_1;
    }

    if(magentaobj.potentiometer_1 != potentiometer_last1 && magentaobj.potentiometer_1 <= potentiometer_last1)
    {
      BGC_g = BGC_g - 10;
      if (BGC_g <= 0)
      {
        buzzer = LOW;
        // Buzzer();
        BGC_g = 0;
      }
      potentiometer_last1 = magentaobj.potentiometer_1;
    }

    if(magentaobj.potentiometer_2 != potentiometer_last2 && magentaobj.potentiometer_2 >= potentiometer_last2)
    {
      BGC_b = BGC_b + 10;
      if (BGC_b >= 250)
      {
        buzzer = HIGH;
        // Buzzer();
        BGC_b = 250;
      }
      potentiometer_last2 = magentaobj.potentiometer_2;
    }

    if(magentaobj.potentiometer_2 != potentiometer_last2 && magentaobj.potentiometer_2 <= potentiometer_last2)
    {
      BGC_b = BGC_b - 10;
      if (BGC_b <= 0)
      {
        buzzer = LOW;
        // Buzzer();
        BGC_b = 0;
      }
      potentiometer_last2 = magentaobj.potentiometer_2;
    }

  break;
  }

}

// void Accelerometer()
// {
//   move = ((magentaobj.accelerometer_x + 1) * 4);
//
// 	if((magentaobj.accelerometer_y >= 0.8) && (magentaobj.accelerometer_y <= 0.95))
// 	{
// 		magentaobj.write((0x80 >> move), 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >= 0.5) && (magentaobj.accelerometer_y <= 0.7))
// 	{
// 		magentaobj.write(0x00, (0x80 >> move), 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >= 0.2) && (magentaobj.accelerometer_y <= 0.4))
// 	{
// 		magentaobj.write(0x00, 0x00, (0x80 >> move), 0x00, 0x00, 0x00, 0x00, 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >= 0) && (magentaobj.accelerometer_y <= 0.2))
// 	{
// 		magentaobj.write(0x00, 0x00, 0x00, (0x80 >> move), 0x00, 0x00, 0x00, 0x00);
// 	}
//
// 	if((magentaobj.accelerometer_y >= -0.2) && (magentaobj.accelerometer_y <= -0))
// 	{
// 		magentaobj.write(0x00, 0x00, 0x00, 0x00, (0x80 >> move), 0x00, 0x00, 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >=  -0.4) && (magentaobj.accelerometer_y <= -0.2))
// 	{
// 		magentaobj.write(0x00, 0x0, 0x00, 0x00, 0x00, (0x80 >> move), 0x00, 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >= -0.7) && (magentaobj.accelerometer_y <= -0.5))
// 	{
// 		magentaobj.write(0x00, 0x00, 0x00, 0x00, 0x00, 0x00, (0x80 >> move), 0x00);
// 	}
// 	if((magentaobj.accelerometer_y >= -0.95) && (magentaobj.accelerometer_y <= -0.8))
// 	{
// 		magentaobj.write(0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, (0x80 >> move));
// 	}
// }

// void Servo()
// {
//   switch (servo)
//   {
//     case SERVO1:
//       magentaobj.setServo1(grad1);
//       break;
//
//     case SERVO2:
//       magentaobj.setServo2(grad2);
//       break;
//   }
// }

// void Button()
// {
//   if(sendData.button1 != button_last1 && sendData.button1 == 1)
//   {
//     magentaobj.sample(0);
//     printf("Sample: 0\n");
//     // acc = ACC;
//     // segment = NORA;
//     // servo = SERVO1;
//
//     // grad1 = random(1, 180);
//
//     // Servo();
//   }
//
//   if(sendData.button2 != button_last2 && sendData.button2 == 1)
//   {
//     magentaobj.sample(1);
//     printf("Sample: 1\n");
//     // change = COLOR;
//     // servo = SERVO1;
//
//     // grad1 = random(1, 180);
//
//     // Servo();
//   }
//
//   if(sendData.button3 != button_last3 && sendData.button3 == 1)
//   {
//     magentaobj.sample(0);
//     printf("Sample: 0\n");
//     // change = BGCOLOR;
//     // servo = SERVO1;
//
//     // grad1 = random(1, 180);
//
//     // Servo();
//   }
//
//   if(sendData.buttonC != button_lastC && sendData.buttonC == 1)
//   {
//     magentaobj.sample(1);
//     printf("Sample: 1\n");
//     // acc = 0;
//     // servo = SERVO2;
//
//     // grad2 = random(1, 180);
//
//     // Servo();
//
//     // r     = 100;
//     // g     = 100;
//     // b     = 100;
//     // BGC_r = 30;
//     // BGC_g = 30;
//     // BGC_b = 30;
//     // segment = REMO;
//   }
//
//   if(sendData.buttonU != button_lastU && sendData.buttonU == 1)
//   {
//     magentaobj.sample(0);
//     printf("Sample: 0\n");
//     // acc = 0;
//     // servo = SERVO2;
//
//     // grad2 = random(1, 180);
//
//     // Servo();
//
//     // r     = 140;
//     // g     = 0;
//     // b     = 0;
//     // BGC_r = 50;
//     // BGC_g = 20;
//     // BGC_b = 0;
//   }
//
//   if(sendData.buttonR != button_lastR && sendData.buttonR == 1)
//   {
//     magentaobj.sample(1);
//     printf("Sample: 1\n");
//     // acc = 0;
//     // servo = SERVO2;
//
//     // grad2 = random(1, 180);
//
//     // Servo();
//
//     // r     = 0;
//     // g     = 0;
//     // b     = 150;
//     // BGC_r = 0;
//     // BGC_g = 20;
//     // BGC_b = 30;
//   }
//
//   if(sendData.buttonD != button_lastD && sendData.buttonD == 1)
//   {
//     magentaobj.sample(0);
//     printf("Sample: 0\n");
//     // acc = 0;
//     // servo = SERVO2;
//
//     // grad2 = random(1, 180);
//
//     // Servo();
//
//     // r     = 0;
//     // g     = 100;
//     // b     = 0;
//     // BGC_r = 0;
//     // BGC_g = 50;
//     // BGC_b = 20;
//   }
//
//   if(sendData.buttonL != button_lastL && sendData.buttonL == 1)
//   {
//     magentaobj.sample(1);
//     printf("Sample: 1\n");
//     // acc = 0;
//     // servo = SERVO2;
//
//     // grad2 = random(1, 180);
//
//     // Servo();
//
//     // r     = 70;
//     // g     = 0;
//     // b     = 140;
//     // BGC_r = 20;
//     // BGC_g = 0;
//     // BGC_b = 50;
//   }
//
//   button_last1 = sendData.button1;
//   button_last2 = sendData.button2;
//   button_last3 = sendData.button3;
//   button_lastC = sendData.buttonC;
//   button_lastU = sendData.buttonU;
//   button_lastR = sendData.buttonR;
//   button_lastD = sendData.buttonD;
//   button_lastL = sendData.buttonL;
// }

// void printStats()
// {
  // printf("change: %i\n", change);
  // printf("Colors: %i-%i-%i-%i-%i-%i\n", r,g,b,BGC_r, BGC_g, BGC_b);
  // printf("color: %i\n", color);
  // printf("segment: %i\n", segment);
  // printf("Button1: %i\n", magentaobj.button_1);
  // printf("button1_last: %i\n", button_last1);
  // printf("Button2: %i\n", magentaobj.button_2);
  // printf("button2_last: %i\n", button_last2);
  // printf("Button3: %i\n", magentaobj.button_3);
  // printf("button3_last: %i\n", button_last3);
  // printf("Button_UP: %i\n", magentaobj.button_Up);
  // printf("button_UP_last: %i\n", button_lastU);
  // printf("Button_RIGHT: %i\n", magentaobj.button_Right);
  // printf("button_RIGHT_last: %i\n", button_lastR);
  // printf("Button_DOWN: %i\n", magentaobj.button_Down);
  // printf("button_DOWN_last: %i\n", button_lastD);
  // printf("Button_LEFT: %i\n", magentaobj.button_Left);
  // printf("button_LEFT_last: %i\n", button_lastL);
  // printf("Button_CENTER: %i\n", magentaobj.button_Center);
  // printf("button_CENTER_last: %i\n", button_lastC);
  // printf("Acc: %i\n", acc);
  // printf ("Grad 1: %i\n", grad1);
  // printf ("Grad 2: %i\n", grad2);
  // printf("Buzzer: %i", buzzer);
  // printf("=== Neue Daten gesendet ===\n");
  // printf("Farbe: R=%d G=%d B=%d\n", sendData.r, sendData.g, sendData.b);
  // printf("BG:    R=%d G=%d B=%d\n", sendData.BGC_r, sendData.BGC_g, sendData.BGC_b);
  // printf("Servo: grad1=%d grad2=%d\n", sendData.grad1, sendData.grad2);
  // printf("Buttons: B1=%d B2=%d B3=%d\n", sendData.button1, sendData.button2, sendData.button3);
  // printf("Joystick: U=%d R=%d D=%d L=%d C=%d\n", sendData.buttonU, sendData.buttonR, sendData.buttonD, sendData.buttonL, sendData.buttonC);
  // printf("Sample: %d\n",sendData.sam);
  // printf("============================\n");
// }

void loop()
{
  delay(100);
  magentaobj.read_io();
  esp_err_t result = 0;

  ChangeColor();
  magentaobj.setColor(r, g, b, BGC_r, BGC_g, BGC_b);
  magentaobj.sample(0);

  CounterBTN ++;
  CounterACC ++;

  if (CounterBTN >= 2)
  {
    createProtocolButtonState(magentaobj.button_1, magentaobj.button_2, magentaobj.button_3, magentaobj.button_Center,
                              magentaobj.button_Up, magentaobj.button_Right, magentaobj.button_Down, magentaobj.button_Left);
    result = esp_now_send(peerAddress1, (uint8_t *) &sendData, sizeof(sendData));
    CounterBTN = 0;
  }

  if (CounterACC >= 5)
  {
    createProtocolAccValue(magentaobj.accelerometer_x, magentaobj.accelerometer_y, magentaobj.accelerometer_z);
    result = esp_now_send(peerAddress1, (uint8_t *) &sendData, sizeof(sendData));
    CounterACC = 0;
  }

  createProtocolRotEncState(magentaobj.potentiometer_0, magentaobj.potentiometer_1, magentaobj.potentiometer_2);
  result = esp_now_send(peerAddress1, (uint8_t *) &sendData, sizeof(sendData));

  createProtocolConfigColor(r, g, b, BGC_r, BGC_g, BGC_b);
  result = esp_now_send(peerAddress1, (uint8_t *) &sendData, sizeof(sendData));

  printf("Button: C: %02i  -  U: %02i  -  R: %02i  -  D:    %02i  -  L:    %02i  -  1:    %02i  -  2: %02i  -  3: %i\n", magentaobj.button_Center, magentaobj.button_Up, magentaobj.button_Right, magentaobj.button_Down, magentaobj.button_Left, magentaobj.button_1, magentaobj.button_2, magentaobj.button_3);
  printf("Farbe : R: %02x  -  G: %02x  -  B: %02x  -  BG_r: %02x  -  BG_g: %02x  -  BG_b: %02x\n", r, g, b, BGC_r, BGC_g, BGC_b);
  printf("RotEnc: L: %02i  -  M: %02i  -  R: %02i\n", magentaobj.potentiometer_0, magentaobj.potentiometer_1, magentaobj.potentiometer_2);
  // printf("Acc   : X:    %02f - Y:    %02f - Z:    %02f\n", magentaobj.accelerometer_x, magentaobj.accelerometer_y, magentaobj.accelerometer_z);
  printf("\n");

  // if (result == ESP_OK) {
  //   printf("Daten gesendet\n");
  // } else {
  //   printf("Fehler beim Senden\n");
  // }

  // Test();
}
