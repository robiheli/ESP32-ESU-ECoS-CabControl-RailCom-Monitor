// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              ECoSRailComDisplayEsp32.h
// erste Bearbeitung  22.10.2026
// letzte Veränderung 15.12.2026
// Programmierer      rh 
// Status             fertig & operational
//
// Dies ist die Hauptdatei des Sketches.
//
// Das Programm verbindet sich mit einer ECoS / CabControl über WLAN und ruft über das
// Netzwerkinterface via TCP/IP RailCom Daten ab. Diese werden auf einem OLED Display
// visualisiert.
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
// Änderungsgeschichte
// v1.0.000 vom 26.11.2027
//   + initiale Version, Start der Revisionierung
//   - Entfernung nicht mehr benötigten Debug-Codes zur Minimierung des seriellen Datenvolumens
// v1.0.001 vom 27.11.2027
//   + Änderung der OLED Datenanzeige im globalen Modus entsprechend dem Detektormodus
//     Abwechselnde Anzeige von Detekorinfo und grafischer Belegtanzeige.
//     Die Schriftgröße der ursprünglichen Anzeige war zu klein.
// v1.0.002 vom 27.11.2026
//   + Optimierungen am seriellen Interface bzgl. Interaktion mit externen Terminalprogrammen,
//     wie z.B. Putty:
//     * Implementierung eines zeichenweisen Echos bei der Eingabe von seriellen Befehle
//     * Korrektur des seriellen Befehls CLS
//     * Ausgabesteuerung für Datenpakete der ECoS / CabControl implementiert
//     * Probleme bei der Eingabe von WLAN Zugangsdaten behoben
//   + Probleme beim WLAN Verbindungsaufbau behoben
//   + Änderung aller Texte von ESP32-C3 auf ESP32
//  v1.0.003 vom 28.11.2026
//   + diverse Korrekturen an Schreibweisen von Texten.
//   + Fehlerhafte Anzeige in Parameter ändern Webseite korrigiert
//   + Anpassungen an Info Webseite
//  v1.0.004 vom 07.12.2026
//   + Korrektur bei Befehlseingabe über das serielle Interface
//   + Ausgabe von HTML request/response Daten in config.h des DIYables_ESP32_WebServer
//     abgestellt.
//   + Webseitenrahmen zur grafische Anzeige von RailCom Daten im Web Interface hinzugefügt.
//   + Webseitenrahmen der Hauptseite um Aufruflink zur grafischen RailCom Anzeige erweitert.
//   + Änderung an Info Webseite bzgl. Gnu Public License v3.
//   + grafische Anzeige von RailCom Daten im Web Interface auscodiert.
//   + IP Adresse der ECoS/CabControl editierbar gemacht. NVRAM Parameter ergänzt.
//   + Befehl DETLIST im seriellen Interface ergänzt.
//   + Befehl KONTRAST im seriellen Interface Wertebereich geändert auf 1..255
//   + Rechtschreibfehler Korrektur in HTMLInfo Webseite.
//  v1.1.000 vom 12.12.2026
//   + erfolgreicher Test auf ESP32-S3.
//   + Auslagerung des Webservers in eine eigene Task, beim ESP32-S3 auf CPU Kern 1,
//     während der restliche Code auf Kern 0 ausgeführt wird.
//   + Anpassung der blockierenden Eingaberoutinen an FREERTOS zur Vermeidung von Watchdog-
//     bedingten Neustarts.
//   + Befehl POWEROFF im seriellen Interface implementiert.
//   + Befehl POWEROFF im Web Interface implementiert.
//   + Power On durch Boot Taster Betätigung für ESP32-S3 implementiert.
//  v 1.2.000 vom 15.12.2026
//   + PoV Modus für Fahrtrichtungsanzeige auf OLED und im Web Interface implementiert
//   + Befehl POVMODUS im seriellen Interface implementiert
//   + Fehlerkorrektur bei Befehl PORTID im seriellen Interface
//   + PoV Modus Einstellung im Web Interface implementiert
//   + Speicherung des PoV Modus im NVRAM implementiert
//   + Laufzeitbibliothek aktualisiert
//         Adafruit GFX Library 2.0.0 --> 2.0.1
//
// ************************************************************************************************

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <DIYables_ESP32_WebServer.h>
#include <nvs_flash.h>
#include <Preferences.h>
#include <ESPCPUTemp.h>
#include "stylescss.h"
#include "HTMLChange.h"
#include "HTMLConfig.h"
#include "HTMLDisplay.h"
#include "HTMLError.h"
#include "HTMLGrafik.h"
#include "HTMLHome.h"
#include "HTMLInfo.h"
#include "HTMLPowerOff.h"
#include "HTMLReset.h"
#include "global.h"
#include "nvram.h"
#include "serialcmd.h"
#include "esucom.h"
#include "serialcmd.h"
#include "railcom.h"
#include "datadisp.h"
#include "webhandler.h"

// **************************************************************************************
// Task des Webservers
//
void webServerTask(void *params) 
{
  server.addRoute("/", handleHome);
  server.addRoute("/index.html", handleHome);
  server.addRoute("/chg", handleChange);
  server.addRoute("/cnf", handleConfig);
  server.addRoute("/dsp", handleDisplay);
  server.addRoute("/grf", handleGrafik);
  server.addRoute("/inf", handleInfo);
  server.addRoute("/rst", handleNeustart);
  server.addRoute("/pwroff", handleAusschalten);

  server.setNotFoundHandler(handleError);

  server.begin();

  //
  // "loop()" Abschnitt der separaten Task
  //
  while (true) 
  {
    //
    // hier macht der Webserver seine Arbeit
    //
    server.handleClient(); 
  }
  delay (1);
} // **** Ende von  void webServerTask (...)  ****************

void setup () 
{
  Preferences myPrefs;

  //
  // CPU Temperatursensor konfigurieren
  // 
  tempSensor.begin ();

  // 
  // Start der seriellen Kommunikation
  //
  Serial.begin(115200);
  delay(500); 
  
  // 
  // Starte Display Handler an I2C Adresse 0x3c und lösche die Anzeige
	//
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);    
	display.ssd1306_command (SSD1306_SETCONTRAST);
  display.ssd1306_command (numKontrast);

  startMeldungAnzeigen();
  
  Serial.println ("\n--- ESP32 ESU ECoS / CabControl RailCom Monitor ---");
  
  //
  // Startmöglichkeit durch Betätigung des Boot Tasters am ESP32-S3
  //
  #ifdef ESP32S3_DEV_MODULE
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_0, 0);
  #endif
  //
  // sofern vorhanden, die angepassten und im NVRAM gespeicherten Parameter auslesen
  //
  myPrefs.begin ("rhengine", true);
  long numMagic = myPrefs.getLong ("RCDM");           // Magic Word als Kennung für gültige Daten im NVRAM abfragen
  myPrefs.end();
  if (numMagic != 0xbeefbabe) 
  {
    //
    // Das NVRAM enthält noch keine Parameterdaten.
    // Also erstmal NVRAM komplett löschen und neu initialisieren.
    //
    Serial.println ("Initialisiere NVRAM");
    initNVRAMPrefs();
  }
  readNVRAMPrefs();

  //
  // OLED Display Kontrast einstellen
  //
	display.ssd1306_command (SSD1306_SETCONTRAST);
  display.ssd1306_command (numKontrast);

  //
  // WLAN Verbindung herstellen,
  // WLAN Zugangsdaten erfassen, falls nach 4 Sekunden kein erfolgreicher Verbindungsaufbau gelang oder
  // keine WLAN Zugangsdaten gespeichert sind
  //
  idx = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
    if (((strSSID == "") && (strPasswort == "")) || (idx == 16))
    {
      erzwingeWLANZugangsdaten ();
      idx = 0;
    }
    Serial.print ("Verbinde mit WLAN: ");
    Serial.println (strSSID);
    if (strHostName != "")
    {
       WiFi.setHostname(strHostName.c_str());
    }
    else
    {
      strHostName = WiFi.getHostname ();
    }
    WiFi.disconnect();
    WiFi.begin (strSSID.c_str(), strPasswort.c_str());
    WiFi.setTxPower (WIFI_POWER_8_5dBm);                // Wichtig, um AUTH_EXPIRE beim Verbindungsaufbau zu vermeiden
    
    while ((WiFi.status() != WL_CONNECTED)  && (idx < 16))
    {
      idx++;
      Serial.print ("."); 
      delay(250);
    }
  }
  Serial.println ();
  Serial.println ("WLAN verbunden!");
  Serial.print ("IP-Adresse des ESP32: ");
  Serial.println (WiFi.localIP());

  // 
  // Verbindung zur ECoS aufbauen
  //
  while (!ecosClient.connected())
  {
    verbindeMitESUICU();
  }
   
  //
  // Ermittlung der über ECoSLink an ECoS / CabControl angeschlossenen ECoSDetector Module
  // und Bestimmung der RailCom fähigen ECoS-Detektoren.
  //
  // Hierzu den Feedback-Manager abfragen, wieviele Rückmeldemodule angemeldet sind
  // get(26,size)  -->  Antwort 26 size [nnn]
  // wobei nnn die Anzahl angeschlossener Rückmeldemodule ist.
  // queryObjects(26) liefert die Objekt-IDs IDn der angeschlossenen Rückmeldemodule,
  // je angemeldetem Modul eine Zeile.
  // get(IDn,railcom) liefert für nicht RailCom fähige Module eine leere Liste, die RailCom 
  // fähigen Rückmeldemodule liefern eine vierzeilige Liste folgenden Aufbaus zurück:
  //     IDn railcom[0..3,ADDR,PHASE]
  // mit
  //     IDn   --> Objekt ID des antwortenden Rückmeldemoduls
  //     0..3  --> RailCom Kanal des Rückmeldemoduls
  //     ADDR  --> über RailCom gemeldete DCC Adresse (kurz, lang oder Consist)
  //     PHASE --> Aufgleisrichtung (Phase des angelegten Gleissignals)
  // Es wird von den ECoS Detektoren nur eine Lok je Meldeabschnitt ausgegeben !
  //
  ermittleECoSDetektorKonfiguration();
         
  // Lok-Manager abfragen, wieviele Loks angemeldet sind.
  // get(10,size) --> Antwort 10 size [nnn]
  // wobei nnn die Anzahl bekannter Lokomotiven ist.
  // queryObjects (10) liefert nun die Objekt-IDs IDx der bekannten Lokomotiven,
  // je Lok eine Zeile. Diese entspricht der oben abgefragten Anzahl bekannter Loks.
  // get(IDx, name, addr, active, dir, realspeed, multi) liefert folgende Antwort
  //     IDx        --> Objekt ID des Fahrzeugs
  //     name       --> Fahrzeug Name / Baureihe 
  //     addr       --> DCC Adresse
  //     active     --> Flag zur Kennzeichnung des Aktivitätsstatus (1==aktiv)
  //     dir        --> Fahrtrichtung (Schlot bzw. FS1 bezogen)
  //     realspeed  --> Vorbildgeschwindigkeit in km/h
  //     multi      --> Flag zur Kennzeichnung einer Mehrfachtraktion (1==aktiv) 
  //
  ermittleECoSLokManagerKonfiguration ();

  //
  // Systemstatus abfragen GO / STOP
  //
  numICUAktiv = anfrageICUSystemStatus();

  //
  // Event-Benachrichtigungen aktivieren
  //
  starteICUBenachrichtigungen ();

  //
  // Webserver Task konfigurieren, starten und auf Abschluß warten
  //
  xTaskCreatePinnedToCore(webServerTask, "httpTask", 16384, NULL, 10, NULL, ARDUINO_RUNNING_CORE);
  delay (500);
  
  //
  // System Prompt anzeigen
  //
  Serial.println ();
  Serial.print ("...> ");

  //
  // Zeitmarke abspeichern
  //
  zeitMarke = millis ();
}  // **** Ende von void setup () ****************


void loop() 
{
  //
  // sofern anstehend, Remotebefehle über serielle Schnittstelle / USB verarbeiten
  //
  behandleSerielleBefehle();
  
  // 
  // Prüfen, ob die Verbindung zur ECoS / CabControl noch steht
  //
  if (!ecosClient.connected()) 
  {
    Serial.println ("Keine Verbindung zu ECoS / CabControl. Neuer Verbindungsversuch in 10 Sekunden.");
    ecosClient.stop();
    delay (10000);
    verbindeMitESUICU();
    return;
  }

  //
  // Testen, ob ECoS / CabControl Daten gesendet hat.
  // Empfangene Datenpakete sequentiell abholen und verarbeiten
  // 
  if (ecosClient.available())
  {
    strECoSDatenpaket = empfangeECoSDatenpaket();
    if (numICUPaketeAnzeigen)
    {
      Serial.println (strECoSDatenpaket);
    }
  } 
  
  //
  // Kommunikation mit der ECoS / CabControl verarbeiten
  //
  verarbeiteECoSRailComDaten ();
  
  //
  // Datenausgabe auf OLED Display aktualisieren
  //
  oledAnzeigeAktualisieren ();

} // **** Ende von void loop () ****************
