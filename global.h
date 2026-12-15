// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              global.h
// Bearbeiter         rh 
// erste Erstellung   22.10.2026
// letzte Bearbeitung 15.12.2026
// Status             fertig & operational
//
// Diese Datei umfasst globale Definitionen und Deklarationen
//
// Copyright © 2026 by threedots. Alle Rechte vorbehalten.
// 
// Dies ist freie Software: Sie darf weitergegeben und/oder verändert werden gemäß
// der Vorgaben der GNU General Public License, Version 3 oder neuer, die von der 
// Free Software Foundation herausgegeben wurde. Eine Version dieser Lizenz liegt diesem
// Quellcode bei.
// Das Original kann hier nachgelesen werden: https://www.gnu.org/licenses/gpl-3.0.html
// Eine deutsche Übersetzung ist hier verfügbar: https://www.gnu.de/documents/gpl.de.html
//
// ************************************************************************************************

#ifndef _GLOBAL_H
#define _GLOBAL_H

//
// Gibt es mehrere CPU Kerne ?
//
#if CONFIG_FREERTOS_UNICORE
#define ARDUINO_RUNNING_CORE 0
#else
#define ARDUINO_RUNNING_CORE 1
#endif


#if (ARDUINO_RUNNING_CORE == 1)
#define WAKEUP_GPIO GPIO00
#endif

#define MAXDETEKTOREN 100                                            // max. Anzahl Rückmeldemodule
#define MAXLOKS       100                                            // max. Anzahl Lokomotiven 
#define MAXBLOCKS     MAXDETEKTOREN * 4                              // max. Anzahl zu überwachender RailCom Blöcke, vier je ECoS Detektor 

#define OLED_BREITE  128                                             // OLED hor. Pixel
#define OLED_HOEHE    32                                             // OLED vert. Pixel

#define MODUSGLOBAL   1                                              // Betriebsmodus globale Anzeige der Belegungszustände aller überwachten Gleisabschnitte
#define MODUSDETEKTOR 2                                              // Betriebsmodus Anzeige der Belegungszustände der vier durch einen einzelnen ECoS Detektor überwachten Gleisabschnitte
#define MODUSLOKAL    3                                              // Betriebsmodus lokale Anzeige des Belegungszustandes eines überwachten Gleisabschnittes

#define OLEDANZEIGEDETEKTORINFO 0                                    // in den Betriebsmodi MODUSGLOBAL und MODUSDETEKTOR wird eine Detektorinfo [2xx,Port] angezeigt
#define OLEDANZEIGEGRAFIK       1                                    // in den Betriebsmodi MODUSGLOBAL und MODUSDETEKTOR wird die aktuelle Belegung des Gleisabschnitts grafisch dargestellt

Adafruit_SSD1306 display(OLED_BREITE, OLED_HOEHE, &Wire, -1);

uint8_t numKontrast = 128;                                           // Kontrast (0..255) des OLED Displays

ESPCPUTemp tempSensor;                                               // ESP32 interner Sensor zur Messung der Kerntemperatur

const String versionCode  = "1.2.000";
const String compileDatum = "15.12.2026";

String strSSID     = "";                                             // WLAN-Name
String strPasswort = "";                                             // WLAN-Passwort
String strHostName = "";                                             // Netzwerkname des Systems
 
String          strECoSIP = "192.168.65.1";                          // IP-Adresse der ECoS / CabControl
const  uint16_t ecos_port = 15471;                                   // Standard PC-Interface Port der ECoS / CabControl

String strECoSDatenpaket = "";                                       // globaler Puffer für Empfangsdaten 

//
// TCP/IP Client zur Kommunikation mit ECoS / CabControl
//
WiFiClient ecosClient;

//
// Webserver Instanz erzeugen
//
DIYables_ESP32_WebServer server;

//
// Befehlszeilenpuffer & Ausführungsflag für Befehlseingaben über die serielle Schnittstelle
//
String strBefehlsZeile   = "";
uint8_t befehlAusfuehren = 0;


int      idx;
int      idxDsp = 0;
uint8_t  anzECoSDetektoren        = 0;                                // Anzahl der aktiven ECoS Detektoren 
uint8_t  anzECoSDetektorenRailCom = 0;                                // Anzahl der RailCom fähigen Decoder Kanäle

uint16_t arECoSDetektorID [MAXDETEKTOREN];                            // Adressliste zur Aufnahme der aktiven Decoder IDs
uint16_t detID, detSubID, dccAddr, detPhase;
uint16_t anzLoks;                                                     // Anzahl registrierter Lokobjekte im Lokmanager

typedef struct _structRailComDaten 
{
  // vom Feedback Manager gelieferte Daten
  uint16_t detID;
  uint8_t  detSubID;
  uint16_t dccAddr;
  uint8_t  detPhase;
} structRailComDaten;

typedef struct _structLokDaten
{
  // vom Lokmanager gelieferte Daten
  uint16_t lokID;
  String   lokName;
  uint16_t dccAddr;
  uint8_t  lokRichtung;
  uint8_t  lokAktiv;
  uint16_t lokGeschwindigkeit;
  uint8_t  lokVerbund;
  String   funcSet;
} structLokDaten;

typedef struct _structECoSDetektorDaten
{
  structRailComDaten port0;
  structRailComDaten port1;
  structRailComDaten port2;
  structRailComDaten port3;
} structECoSDetektorDaten;

structRailComDaten arRailComDaten [MAXBLOCKS];                       // Array zur Aufnahme der RailCom Blocks samt RailCom Daten  
structLokDaten arLokDaten [MAXLOKS];                                 // Lok-Liste  

uint8_t  numDetektorAnzeigeIdx = 0;
uint8_t  numBetriebsModus      = 0;
uint8_t  numDetektorID         = 0;
uint8_t  numDetektorPort       = 0;
uint16_t numRefreshZyklus      = 2500;                               // Refresh Web Display 
uint16_t numOledZyklus         = 1250;                               // jeweilige Anzeigedauer im Betriebsmodus MODUSDETEKTOR 
uint8_t  numAnzeigenWechsel    = 0;                                  // Flagge zum Wechsel zwischen Detektorinfo [2xx, Port] und Grafikanzeige
uint32_t zeitMarke             = 0;                                  // Zeitmarke zur Steuerung bestimmter Funktionen    
uint8_t  numICUPaketeAnzeigen  = 0;                                  // Steuert die Anzeige von Datenpaketen der ECoS / CabControl

#define OIDMODEL             1
#define OIDFEEDBACKMODULE  200
#define OIDLOCOMOTIVE     1000

#define STATUSSTOP 0

uint8_t numICUAktiv        = 0;                                        // Zentrale STOP / GO für Gleisspannung 

uint8_t numWiederholung    = 0;                                        // Schleifenzähler für gescheiterten Verbindungsaufbau zur ECoS / CabControl

#define POVMODUSFS           1
#define POVMODUSVIEW         2
uint8_t numPovModus        = 1;                                        // PoV Modus : 1 == FS View, 2 == externer Betrachtermodus

class ZeitSpanne {
 public:
   ZeitSpanne(int32_t milliSekunden = 0L);
   ZeitSpanne(int16_t tage, int8_t stunden, int8_t minuten, int8_t sekunden, int16_t milliSekunden);
   ZeitSpanne(const ZeitSpanne &copy);
 
   int16_t tage()          const { return _milliSekunden / 86400000L        ; }
   int8_t  stunden()       const { return _milliSekunden / 3600000L % 24    ; }
   int8_t  minuten()       const { return _milliSekunden / 60000L   % 60    ; }
   int8_t  sekunden()      const { return _milliSekunden / 1000L    % 60    ; }
   int16_t milliSekunden() const { return _milliSekunden            % 1000L ; }
   
   ZeitSpanne operator+(const ZeitSpanne &right) const;
   ZeitSpanne operator-(const ZeitSpanne &right) const;
 
 protected:
   int32_t _milliSekunden; 
 };

/**************************************************************************/
/*!
    @brief  Erzeugt ein neues ZeitSpanne Objekt in Millisekunden
    @param milliSekunden Spanne in Millisekunden
*/
/**************************************************************************/
ZeitSpanne::ZeitSpanne(int32_t milliSekunden) : _milliSekunden(milliSekunden) {}

/**************************************************************************/
/*!
    @brief  erzeugt ein neues ZeitSpanne Objekt unter Verwendung von 
   Tage/Stunden/Minuten/Sekunden/Millisekunden, z.B. erzeuge ein ZeitSpanne Objekt 
   mit einer  Dauer von 3 Stunden, 45 Minuten und 26 Sekunden:
   new Zeitspanne (0, 3, 45, 26, 0);
    @param tage anteilige Tage
    @param stunden anteilige Stunden
    @param minuten anteilige Minuten
    @param sekunden anteilige Sekunden
    @param milliSekunden anteilige Millisekunden
*/
/**************************************************************************/
ZeitSpanne::ZeitSpanne(int16_t tage, int8_t stunden, int8_t minuten, int8_t sekunden, int16_t milliSekunden)
    : _milliSekunden((int32_t) tage          * 86400000L + 
                     (int32_t) stunden       * 3600000L  +
                     (int32_t) minuten       * 60000L    + 
                     (int32_t) sekunden      * 1000L     + 
                     (int32_t) milliSekunden) {}

/**************************************************************************/
/*!
    @brief  Copy Konstruktor, erzeuge ZeitSpanne Objekt durch Kopieren eines vorhandenen
    @param copy das zu kopierende ZeitSpanne Objekt
*/
/**************************************************************************/
ZeitSpanne::ZeitSpanne(const ZeitSpanne &copy) : _milliSekunden(copy._milliSekunden) {}

/**************************************************************************/
/*!
    @brief  Addition eines ZeitSpanne Objektes
    @param right zu addierendes ZeitSpanne Objekt
    @return neues ZeitSpanne Objekt, das die Summe enthält
*/
/**************************************************************************/
ZeitSpanne ZeitSpanne::operator+(const ZeitSpanne &right) const {
  return ZeitSpanne(_milliSekunden + right._milliSekunden);
}

/**************************************************************************/
/*!
    @brief  Subtraktion  eines ZeitSpanne Objektes
    @param right abzuziehendes ZeitSpanne Objekt
    @return neues ZeitSpanne Objekt, das die Differenz enthält
*/
/**************************************************************************/
ZeitSpanne ZeitSpanne::operator-(const ZeitSpanne &right) const {
  return ZeitSpanne(_milliSekunden - right._milliSekunden);
}

#endif