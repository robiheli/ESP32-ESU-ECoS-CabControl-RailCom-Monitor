// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              nvram.h
// Erste Bearbeitung  09.11.2026
// Letzte Veränderung 14.12.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// Funktionen zur nichtflüchtigen Speicherung von Konfigurationsdaten im Flashspeicher des ESP32  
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
#ifndef NVRAM_H
#define NVRAM_H


// **************************************************************************************
// Funktion zum Schreiben von Konfigurationsdaten in den Flashspeicher des ESP32
//
void writeNVRAMPrefs () 
{
  Preferences myPrefs;

  myPrefs.begin     ("rhengine", false);
  myPrefs.putInt    ("MODE", numBetriebsModus);            // Betriebsmodus lokal == 3, detektor == 2, global == 1
  myPrefs.putInt    ("POVM", numPovModus);                 // PoV Modus :  1 == FS View, 2 == externer Betrachtermodus
  myPrefs.putInt    ("EDID", numDetektorID);               // ECoSDetector Objekt ID der ECoS / CabControl für lokalen Betriebsmodus 
  myPrefs.putInt    ("EDPT", numDetektorPort);             // ECoSDetector Objekt SubID (Port) für lokalen Betriebsmodus 
  myPrefs.putInt    ("DSPC", numKontrast);                 // OLED Kontrast
  myPrefs.putInt    ("IDAT", numICUPaketeAnzeigen);        // Anzeigesteuerung für Datenpakete von der ECoS / CabControl
  myPrefs.putInt    ("OLED", numOledZyklus);               // jeweilige OLED Anzeigedauer im Betriebsmodus MODUSDETEKTOR 
  myPrefs.putInt    ("RDLY", numRefreshZyklus);            // Aktualisierungsintervall für Webanzeige in Sekunden
  myPrefs.putString ("ICIP", strECoSIP);                   // IP Adresse der ECoS / CabControl
  myPrefs.putString ("SSID", strSSID);                     // WLAN Name
  myPrefs.putString ("PASS", strPasswort);                 // WLAN Passwort
  myPrefs.putString ("HOST", strHostName);                 // Hostname im IP Netzwerk 
  myPrefs.end();
}  // **** Ende von void writeNVRAMPrefs () ****************


// **************************************************************************************
// Funktion zum Lesen der Konfigurationsdaten aus dem Flashspeicher des ESP32
//
void readNVRAMPrefs () 
{
  Preferences myPrefs;

  myPrefs.begin ("rhengine", true);
  numBetriebsModus     = myPrefs.getInt    ("MODE", 1);
  numPovModus          = myPrefs.getInt    ("POVM", 0);
  numDetektorID        = myPrefs.getInt    ("EDID", 0);
  numDetektorPort      = myPrefs.getInt    ("EDPT", 0);
  numKontrast          = myPrefs.getInt    ("DSPC", 64);
  numICUPaketeAnzeigen = myPrefs.getInt    ("IDAT", 0); 
  numOledZyklus        = myPrefs.getInt    ("OLED", 1000);
  numRefreshZyklus     = myPrefs.getInt    ("RDLY", 2500);
  strECoSIP            = myPrefs.getString ("ICIP", "192.168.65.1");
  strSSID              = myPrefs.getString ("SSID", "");
  strPasswort          = myPrefs.getString ("PASS", "");
  strHostName          = myPrefs.getString ("HOST", "");
  myPrefs.end();
}  // **** Ende von void readNVRAMPrefs () ****************


// **************************************************************************************
// Funktion zum Initialisieren des Flashspeichers des ESP32
//
void initNVRAMPrefs () 
{
  Preferences myPrefs;
  nvs_flash_erase();
  nvs_flash_init();
      
  myPrefs.begin     ("rhengine", false);
  myPrefs.putLong   ("RCDM", 0xbeefbabe);                            // Magic Word
  myPrefs.putInt    ("MODE", 1);                                     // Betriebsmodus global == 1, lokal Detektor == 2, lokal == 1
  myPrefs.putInt    ("POVM", 1);                                     // PoV Modus :  1 == FS View, 2 == externer Betrachtermodus
  myPrefs.putInt    ("EDID", 0);                                     // ECoSDetector Objekt ID der ECoS / CabControl für lokalen Betriebsmodus 
  myPrefs.putInt    ("EDPT", 0);                                     // ECoSDetector Objekt SubID (Port) für lokalen Betriebsmodus 
  myPrefs.putInt    ("DSPC", 64);                                    // OLED Kontrast
  myPrefs.putInt    ("IDAT", 0);                                     // Anzeigesteuerung für Datenpakete von der ECoS / CabControl
  myPrefs.putInt    ("OLED", 1250);                                  // jeweilige OLED Anzeigedauer im Betriebsmodus MODUSDETEKTOR
  myPrefs.putInt    ("RDLY", 2500);                                  // Aktualisierungsintervall für Webanzeige in Sekunden
  myPrefs.putString ("ICIP", "192.168.65.1");                        // IP Adresse der ECos / CabControl
  myPrefs.putString ("SSID", "");                                    // WLAN Name
  myPrefs.putString ("PASS", "");                                    // WLAN Passwort
  myPrefs.putString ("HOST", "");                                    // Hostname im IP Netzwerk
  myPrefs.end();
}  // **** Ende von void initNVRAMPrefs () ****************

#endif