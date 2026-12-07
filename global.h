// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              global.h
// Bearbeiter         rh 
// erste Erstellung   22.10.2026
// letzte Bearbeitung 06.12.2026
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

const String versionCode  = "1.0.004";
const String compileDatum = "07.12.2026";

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

uint8_t numICUAktiv = 0;

uint8_t numWiederholung = 0;                                          // Schleifenzähler für gescheiterten Verbindungsaufbau zur ECoS / CabControl
#endif