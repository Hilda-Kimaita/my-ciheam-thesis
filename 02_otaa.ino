/*
#include <SPI.h>

#define NSS   PA4
#define RST   PA2
#define LED   PC13

void loraWrite(uint8_t addr, uint8_t value) {
  digitalWrite(NSS, LOW);
  SPI.transfer(addr | 0x80);
  SPI.transfer(value);
  digitalWrite(NSS, HIGH);
}

uint8_t loraRead(uint8_t addr) {
  digitalWrite(NSS, LOW);
  SPI.transfer(addr & 0x7F);
  uint8_t val = SPI.transfer(0x00);
  digitalWrite(NSS, HIGH);
  return val;
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);

  pinMode(NSS, OUTPUT);
  digitalWrite(NSS, HIGH);

  pinMode(RST, OUTPUT);
  digitalWrite(RST, HIGH);

  Serial.begin(115200);
  delay(300);

  SPI.begin();  
  SPI.beginTransaction(SPISettings(8E6, MSBFIRST, SPI_MODE0));

  // Reset hardware
  digitalWrite(RST, LOW);
  delay(10);
  digitalWrite(RST, HIGH);
  delay(10);

  Serial.println("Test diretto SPI sul LoRa...");

  uint8_t version = loraRead(0x42);  // RegVersion
  Serial.print("RegVersion: 0x");
  Serial.println(version, HEX);

  if (version == 0x12) {
    Serial.println("✅ SX1276 rilevato");
  } else {
    Serial.println("❌ Nessuna risposta corretta");
    digitalWrite(LED, LOW);
  }
}

void loop() {
  digitalWrite(LED, LOW);
  delay(200);
  digitalWrite(LED, HIGH);
  delay(800);
}
*/
/*
#include <lmic.h>
#include <hal/hal.h>
#include <SPI.h>

// ================= Pin mapping SX1276 → Blue Pill =================
const lmic_pinmap lmic_pins = {
  .nss = A4,
  .rxtx = LMIC_UNUSED_PIN,
  .rst  = A2,
  .dio  = {A3, LMIC_UNUSED_PIN, LMIC_UNUSED_PIN}
};

// ================= LED onboard =================
#define LED PC13

// ================= OTAA credentials =================
static const u1_t PROGMEM DEVEUI[8] = { 0xA3,0x30,0x07,0xD0,0x7E,0xD5,0xB3,0x70 };
static const u1_t PROGMEM APPEUI[8] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
static const u1_t PROGMEM APPKEY[16] = { 
    0xD7,0x92,0xF9,0x60,0xD3,0x16,0x94,0xC1,
    0xBC,0x9C,0x7D,0xA9,0xB9,0xE2,0x22,0x4A
};

// ================= Funzioni LMIC =================
void os_getDevKey(u1_t* buf){ memcpy_P(buf, APPKEY, 16); }
void os_getArtEui(u1_t* buf){ memcpy_P(buf, APPEUI, 8); }
void os_getDevEui(u1_t* buf){ memcpy_P(buf, DEVEUI, 8); }

// ================= Funzione per leggere RegVersion =================
uint8_t readSX1276Version() {
    uint8_t version;
    SPI.beginTransaction(SPISettings(8E6, MSBFIRST, SPI_MODE0));
    digitalWrite(lmic_pins.nss, LOW);
    SPI.transfer(0x42 & 0x7F); // MSB=0 per read
    version = SPI.transfer(0x00);
    digitalWrite(lmic_pins.nss, HIGH);
    SPI.endTransaction();
    return version;
}

// ================= Callback eventi LMIC =================
void onEvent(ev_t ev) {
    Serial.print(F("Evento LMIC: "));
    Serial.println(ev);

    switch(ev) {
        case EV_JOINED:
            Serial.println(F("Join completato!"));
            for(int i=0;i<3;i++){
                digitalWrite(LED, LOW);
                delay(200);
                digitalWrite(LED,HIGH);
                delay(200);
            }
            break;
        case EV_TXCOMPLETE:
            Serial.println(F("Pacchetto trasmesso"));
            digitalWrite(LED, LOW);
            delay(100);
            digitalWrite(LED, HIGH);
            break;
        default:
            break;
    }
}

// ================= Job di invio =================
static osjob_t sendjob;
void do_send(osjob_t* j){
    static uint8_t payload[] = "Test LMIC";
    LMIC_setTxData2(1, payload, sizeof(payload)-1, 0);
    Serial.println(F("Invio pacchetto..."));
}

// ================= Setup =================
void setup() {
    pinMode(LED, OUTPUT);
    digitalWrite(LED,HIGH); // LED spento

    Serial.begin(115200);
    delay(300);

    Serial.println(F("=== Test SX1276 + LMIC ==="));

    SPI.begin();

    // ================= Test SX1276 prima di LMIC =================
    uint8_t version = readSX1276Version();
    if(version != 0x00){
        Serial.print(F("Modulo SX1276 risponde, RegVersion = 0x"));
        Serial.println(version, HEX);
        for(int i=0;i<3;i++){
            digitalWrite(LED, LOW);
            delay(200);
            digitalWrite(LED, HIGH);
            delay(200);
        }
    } else {
        Serial.println(F("Modulo NON risponde! Controlla cablaggio."));
        for(;;); // blocca qui
    }

    // ================= Inizializza LMIC =================
    os_init();
    LMIC_reset();
    LMIC_startJoining();
}

// ================= Loop =================
void loop() {
    os_runloop_once();

    // Invia pacchetto se join completato e TX non pendente
    if(LMIC.devaddr != 0 && !(LMIC.opmode & OP_TXRXPEND)){
        do_send(&sendjob);
        delay(5000); // intervallo tra pacchetti
    }
}
*/





/*******************************************************************************
 * Copyright (c) 2015 Thomas Telkamp and Matthijs Kooijman
 * Copyright (c) 2018 Terry Moore, MCCI
 *
 * Permission is hereby granted, free of charge, to anyone
 * obtaining a copy of this document and accompanying files,
 * to do whatever they want with them without any restriction,
 * including, but not limited to, copying, modification and redistribution.
 * NO WARRANTY OF ANY KIND IS PROVIDED.
 *
 * This example sends a valid LoRaWAN packet with payload "Hello,
 * world!", using frequency and encryption settings matching those of
 * the The Things Network.
 *

 * This uses OTAA (Over-the-air activation), where where a DevEUI and
 * application key is configured, which are used in an over-the-air
 * activation procedure where a DevAddr and session keys are
 * assigned/generated for use with all further communication.
 *
 * Note: LoRaWAN per sub-band duty-cycle limitation is enforced (1% in
 * g1, 0.1% in g2), but not the TTN fair usage policy (which is probably
 * violated by this sketch when left running for longer)!

 * To use this sketch, first register your application and device with
 * the things network, to set or generate an AppEUI, DevEUI and AppKey.
 * Multiple devices can use the same AppEUI, but each device has its own
 * DevEUI and AppKey.
 *
 * Do not forget to define the radio type correctly in
 * arduino-lmic/project_config/lmic_project_config.h or from your BOARDS.txt.
 *
 *******************************************************************************/

//EDIT lmic_project_config.h to set the correct frequency.

#include <lmic.h>
#include <hal/hal.h>
#include <SPI.h>

//
// For normal use, we require that you edit the sketch to replace FILLMEIN
// with values assigned by the TTN console. However, for regression tests,
// we want to be able to compile these scripts. The regression tests define
// COMPILE_REGRESSION_TEST, and in that case we define FILLMEIN to a non-
// working but innocuous value.
//
#ifdef COMPILE_REGRESSION_TEST
# define FILLMEIN 0
#else
# warning "You must replace the values marked FILLMEIN with real values from the TTN control panel!"
# define FILLMEIN (#dont edit this, edit the lines that use FILLMEIN)
#endif

// This EUI must be in little-endian format, so least-significant-byte
// first. When copying an EUI from ttnctl output, this means to reverse
// the bytes. For TTN issued EUIs the last bytes should be 0xD5, 0xB3,
// 0x70.
static const u1_t PROGMEM APPEUI[8]={ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
void os_getArtEui (u1_t* buf) { memcpy_P(buf, APPEUI, 8);}

// This should also be in little endian format, see above.
static const u1_t PROGMEM DEVEUI[8] = { 0xE3, 0x30, 0x07, 0xD0, 0x7E, 0xD5, 0xB3, 0x70 };
void os_getDevEui (u1_t* buf) { memcpy_P(buf, DEVEUI, 8);}

// This key should be in big endian format (or, since it is not really a
// number but a block of memory, endianness does not really apply). In
// practice, a key taken from ttnctl can be copied as-is.
static const u1_t PROGMEM APPKEY[16] = { 
    0xD0, 0xB3, 0x83, 0x58, 0xC7, 0x88, 0x8C, 0x47, 
    0xC2, 0xB2, 0x51, 0xB6, 0x63, 0x3A, 0xC2, 0x5A
 };
void os_getDevKey (u1_t* buf) {  memcpy_P(buf, APPKEY, 16);}

static osjob_t sendjob;

// Schedule TX every this many seconds (might become longer due to duty
// cycle limitations).
const unsigned TX_INTERVAL = 60;

// Pin mapping
const lmic_pinmap lmic_pins = {
    .nss = PA4,
    .rxtx = LMIC_UNUSED_PIN,
    .rst = PA2,
    .dio = {PA3, PA1, LMIC_UNUSED_PIN},
};

void printHex2(unsigned v) {
    v &= 0xff;
    if (v < 16)
        Serial.print('0');
    Serial.print(v, HEX);
}

void onEvent (ev_t ev) {
    Serial.print(os_getTime());
    Serial.print(": ");
    switch(ev) {
        case EV_SCAN_TIMEOUT:
            Serial.println(F("EV_SCAN_TIMEOUT"));
            break;
        case EV_BEACON_FOUND:
            Serial.println(F("EV_BEACON_FOUND"));
            break;
        case EV_BEACON_MISSED:
            Serial.println(F("EV_BEACON_MISSED"));
            break;
        case EV_BEACON_TRACKED:
            Serial.println(F("EV_BEACON_TRACKED"));
            break;
        case EV_JOINING:
            Serial.println(F("EV_JOINING"));
            break;
        case EV_JOINED:
            Serial.println(F("EV_JOINED"));
            {
              u4_t netid = 0;
              devaddr_t devaddr = 0;
              u1_t nwkKey[16];
              u1_t artKey[16];
              LMIC_getSessionKeys(&netid, &devaddr, nwkKey, artKey);
              Serial.print("netid: ");
              Serial.println(netid, DEC);
              Serial.print("devaddr: ");
              Serial.println(devaddr, HEX);
              Serial.print("AppSKey: ");
              for (size_t i=0; i<sizeof(artKey); ++i) {
                if (i != 0)
                  Serial.print("-");
                printHex2(artKey[i]);
              }
              Serial.println("");
              Serial.print("NwkSKey: ");
              for (size_t i=0; i<sizeof(nwkKey); ++i) {
                      if (i != 0)
                              Serial.print("-");
                      printHex2(nwkKey[i]);
              }
              Serial.println();
            }
            // Disable link check validation (automatically enabled
            // during join, but because slow data rates change max TX
	        // size, we don't use it in this example.
            LMIC_setLinkCheckMode(0);
            break;
        /*
        || This event is defined but not used in the code. No
        || point in wasting codespace on it.
        ||
        || case EV_RFU1:
        ||     Serial.println(F("EV_RFU1"));
        ||     break;
        */
        case EV_JOIN_FAILED:
            Serial.println(F("EV_JOIN_FAILED"));
            break;
        case EV_REJOIN_FAILED:
            Serial.println(F("EV_REJOIN_FAILED"));
            break;
        case EV_TXCOMPLETE:
            Serial.println(F("EV_TXCOMPLETE (includes waiting for RX windows)"));
            if (LMIC.txrxFlags & TXRX_ACK)
              Serial.println(F("Received ack"));
            if (LMIC.dataLen) {
              Serial.print(F("Received "));
              Serial.print(LMIC.dataLen);
              Serial.println(F(" bytes of payload"));
            }
            // Schedule next transmission
            os_setTimedCallback(&sendjob, os_getTime()+sec2osticks(TX_INTERVAL), do_send);
            break;
        case EV_LOST_TSYNC:
            Serial.println(F("EV_LOST_TSYNC"));
            break;
        case EV_RESET:
            Serial.println(F("EV_RESET"));
            break;
        case EV_RXCOMPLETE:
            // data received in ping slot
            Serial.println(F("EV_RXCOMPLETE"));
            break;
        case EV_LINK_DEAD:
            Serial.println(F("EV_LINK_DEAD"));
            break;
        case EV_LINK_ALIVE:
            Serial.println(F("EV_LINK_ALIVE"));
            break;
        /*
        || This event is defined but not used in the code. No
        || point in wasting codespace on it.
        ||
        || case EV_SCAN_FOUND:
        ||    Serial.println(F("EV_SCAN_FOUND"));
        ||    break;
        */
        case EV_TXSTART:
            Serial.println(F("EV_TXSTART"));
            break;
        case EV_TXCANCELED:
            Serial.println(F("EV_TXCANCELED"));
            break;
        case EV_RXSTART:
            /* do not print anything -- it wrecks timing */
            break;
        case EV_JOIN_TXCOMPLETE:
            Serial.println(F("EV_JOIN_TXCOMPLETE: no JoinAccept"));
            break;

        default:
            Serial.print(F("Unknown event: "));
            Serial.println((unsigned) ev);
            break;
    }
}

void do_send(osjob_t* j) {
    // Check if there is not a current TX/RX job running
    if (LMIC.opmode & OP_TXRXPEND) {
        Serial.println(F("OP_TXRXPEND, not sending"));
    } else {
        // Read ADC value from A0
        int adcValue = analogRead(A0);

        // Create a buffer to hold the string, 5 chars = 4 digits + null terminator
        char buffer[5];
        snprintf(buffer, sizeof(buffer), "%04d", adcValue);  

        // Send the buffer as payload
        LMIC_setTxData2(1, (uint8_t*)buffer, strlen(buffer), 0);

        Serial.print(F("Packet queued with value: "));
        Serial.println(buffer);
    }
    // Next TX is scheduled after TX_COMPLETE event.
}

void setup() {
    Serial.begin(115200);
    delay(300);
    Serial.println(F("Starting"));

    #ifdef VCC_ENABLE
    // For Pinoccio Scout boards
    pinMode(VCC_ENABLE, OUTPUT);
    digitalWrite(VCC_ENABLE, HIGH);
    delay(1000);
    #endif

    // LMIC init
    os_init();
    // Reset the MAC state. Session and pending data transfers will be discarded.
    LMIC_reset();

    // Start job (sending automatically starts OTAA too)
    do_send(&sendjob);
}

void loop() {
    os_runloop_once();
}

