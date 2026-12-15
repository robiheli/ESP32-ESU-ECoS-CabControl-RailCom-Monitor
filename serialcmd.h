// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              serialcmd.h
// Erste Bearbeitung  09.11.2026
// Letzte Veränderung 15.12.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// Funktionen zur Eingabe von SSID und Passwort für das WLAN des ESP32 sowie
// weiterer Konfigurationsdaten. 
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
#ifndef SERIALCMD_H
#define SERIALCMD_H

// Vorwärtsdeklarationen
void beendeICUBenachrichtigungen (void);


// **************************************************************************************
// Funktion zum zwangsweisen Erfassen von WLAN Verbindungsdaten über die serielle Schnittstelle (USB).
//

void erzwingeWLANZugangsdaten ()
{
  int ch = -1;

  if (befehlAusfuehren == 0)
  {
    //
    // Vorgeplänkel zur Erfassung des WLAN Namens
    //
    Serial.println ();
    Serial.println ("---------------------------------------------");
    Serial.println ("WLAN Zugangsdaten müssen eingegeben werden!");
    Serial.print   ("WLAN SSID : ");
    
    //
    // seriellen Eingangspuffer leeren und Eingabe des Passwortes
    //
    while (Serial.available())
    {
      Serial.read ();
      delay (1);
    }
    
    strSSID     = "";
    strPasswort = "";
    ch = -1;

    befehlAusfuehren = 1;
  }
  
  //
  // WLAN Namen erfassen
  //
  while ((ch != '\r') && (befehlAusfuehren == 1))
  {
    if (Serial.peek ())
    {
      ch = Serial.read();
    }
    else
    {
      ch = -1;
    }
    if (ch == '\r')
    {
      befehlAusfuehren = 2;
    }
    else if (ch != -1)
    {
      Serial.print ((char) ch);
      strSSID += char (ch);
    }
    delay(1);
  }
  //
  // seriellen Eingangspuffer leeren und Eingabe des Passwortes
  //
  while (Serial.available())
  {
    Serial.read ();
  }
  
  //
  // WLAN Passwort erfassen
  //
  ch = -1;
  Serial.print ("\r\nWLAN Passwort : ");
  
  while ((ch != '\r') && (befehlAusfuehren == 2))
  {
    if (Serial.peek ())
    {
      ch = Serial.read();
    }
    else
    {
      ch = -1;
    }
    if (ch == '\r')
    {
      befehlAusfuehren = 3;
    }
    else if (ch != -1)
    {
      Serial.print ((char) ch);
      strPasswort += (char) ch;
    }
    delay(1);
  }
  if (befehlAusfuehren == 3)
  {
    Serial.println();
    befehlAusfuehren = 0;
  }
} // **** Ende von void erzwingeWLANZugangsdaten () ****************

void erfasseICUIP()
{
  int ch = -1;

  if (befehlAusfuehren == 0)
  {
    //
    // seriellen Eingangspuffer leeren und Eingabe des Passwortes
    //
    while (Serial.available())
    {
      Serial.read ();
    }
    strECoSIP = "";
    befehlAusfuehren = 1;
    Serial.println ();
    Serial.println ("---------------------------------------------");
    Serial.println ("IP Adresse der ESU ECoS / CabControl eingeben!");
    Serial.print   ("ESU ICU IP : ");
  }
  //
  // ESU ICU IP Adresse erfassen
  //
  while ((ch != '\r') && (befehlAusfuehren == 1))
  {
    if (Serial.peek ())
    {
      ch = Serial.read();
    }
    else
    {
      ch = -1;
    }
    if (ch == '\r')
    {
      Serial.println ();
      befehlAusfuehren = 2;
    }
    else if (ch != -1)
    {
      Serial.print ((char) ch);
      strECoSIP += char (ch);
    }
    delay(1);
  }
  befehlAusfuehren = 0;
} // **** Ende von void erfasseICUIP () ****************


// **************************************************************************************
// Funktion zum Erfassen und Ausführen von Befehlen des ESP32 über die serielle Schnittstelle (USB).
//
void behandleSerielleBefehle () 
{
  char    ch              = 0;
  String  strBefehl       = "";

  if (Serial.available () && (befehlAusfuehren == 0))
  {
    ch = Serial.read();
    if (ch == '\r')
    {
      befehlAusfuehren = 1;
    }
    else
    {
      Serial.print (ch);
      strBefehlsZeile += ch;
    }
  }
  if (befehlAusfuehren == 1)
  {  
    strBefehlsZeile.trim();
    strBefehl = strBefehlsZeile.substring(0, strBefehlsZeile.indexOf (" "));
    strBefehl.trim ();
    Serial.println ();
    strBefehl.toUpperCase ();
    //
    // seriellen Eingabepuffer leeren
    //
    while (Serial.available())
    {
      Serial.read ();
    }
    if (strBefehl == "MENU")
    {
      Serial.println ();
      Serial.println (" Befehlsübersicht");
      Serial.println ("------------------");
      Serial.println ("SSID <WLAN Name");
      Serial.println ("    WLAN Name.");
      Serial.println ("PASSWORT <Passwort>");
      Serial.println ("    WLAN Passwort.");
      Serial.println ("HOSTNAME <Name>");
      Serial.println ("    Netzwerkname des ESP32");
      Serial.println ("BETRIEBSMODUS <Wert>");
      Serial.println ("    Anzeigemodus (1..3) des OLED Displays.");
      Serial.println ("DETID <Wert>");
      Serial.println ("    Objekt-ID (>=200) des zu überwachenden ESU RailCom Detektor Moduls.");
      Serial.println ("PORTID <Wert>");
      Serial.println ("    zu überwachender Port (0..3) des ESU RailCom Detektor Moduls.");
      Serial.println ("CLS");
      Serial.println ("    löscht den Inhalt des Terminalfensters, sofern unterstützt.");
      Serial.println ("ESPSTATUS");
      Serial.println ("    listet aktuelle Betriebsdaten des ESP32 auf.");
      Serial.println ("ICUDATENANZEIGE <Wert>");
      Serial.println ("    Ausgabesteuerung (0..1) zur Ausgabe der von ECoS / CabControl empfangenen");
      Serial.println ("    Datenpakete im seriellen Terminalfenster.");
      Serial.println ("ICUIPADRESSE <IP Adresse>");
      Serial.println ("    ändert die IP Adresse der ECoS / CabControl.");
      Serial.println ("INFO");
      Serial.println ("    zeigt Informationen zum ESU ECoS / CabControl RailCom Monitor an.");
      Serial.println ("KONTRAST <Wert>");
      Serial.println ("    stellt die Helligkeit (1..255) des OLED Displays ein.");
      Serial.println ("MENU");
      Serial.println ("    zeigt diese Befehlsübersicht an.");
      Serial.println ("NEUSTART");
      Serial.println ("    Mit 2 Sekunden Verzögerung wird ein Neustart des Systems durchgeführt.");
      Serial.println ("OLEDZYKLUS <Wert>");
      Serial.println ("    ändert den Wert der Anzeigeperiode des OLEDs in den globalen und detektor-");
      Serial.println ("    bezogenen Betriebsmodi in Millisekunden.");
      Serial.println ("PARAMETER");
      Serial.println ("    Anzeige aller änderbaren Parameter in Listenform.");
      Serial.println ("POVMODUS <Wert>");
      Serial.println ("    Führerstand- oder benutzerorientierte Anpassung der Fahrtrichtungsanzeige.");
      Serial.println ("POWEROFF");
      Serial.println ("    schaltet den ESP32 ab.");
      Serial.println ("REFRESHZYKLUS <Wert>");
      Serial.println ("    ändert das Aktualisierungsintervall für die Web Datenanzeige in Millisekunden.");
      Serial.println ("SPEICHERN");
      Serial.println ("    Speicherung der änderbaren Parameter im nichtflüchtigen NVRAM.");
      Serial.println ("    ACHTUNG: WLAN Zugangsdaten werden unverschlüsselt im NVRAM abgelegt!");
      Serial.println ("VORGABEWERTE");
      Serial.println ("Alle änderbaren Parameter werden auf Vorgabewerte zurückgesetzt.");
      Serial.println ();
    }
    else if (strBefehl == "SSID")
    {
      strSSID =  strBefehlsZeile.substring (strBefehlsZeile.indexOf (" "));
      strSSID.trim();
      Serial.println ();
      Serial.print ("SSID erfolgreich geändert. "); Serial.println (strSSID);
    }
    else if (strBefehl == "PASSWORT")
    {
      strPasswort = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" "));
      strPasswort.trim();
      Serial.println ();
      Serial.println ("PASSWORT erfolgreich geändert.");
    }
    else if (strBefehl == "HOSTNAME")
    {
      strHostName = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" "));
      strHostName.trim();
      Serial.println ();
      Serial.println ("HOSTNAME erfolgreich geändert.");
    }
    else if (strBefehl == "BETRIEBSMODUS")
    {
      uint8_t numModus = 0;
      numModus = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if ((numModus>=1) && (numModus <= 3))
      {
        numBetriebsModus = numModus;
        Serial.println ("BETRIEBSMODUS erfolgreich geändert.");
      }
      else
      {
        Serial.println ("BETRIEBSMODUS wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "CLS")
    {
      Serial.print ("\033c");
    }
    else if (strBefehl == "ESPSTATUS")
    {
      char chBuffer[512] = "";

      ZeitSpanne dauer = ZeitSpanne(millis());

      Serial.println ();
      Serial.println ("CPU " + String (ESP.getChipModel()) + " mit " + String (ESP.getChipCores()) + " Prozessorkernen.");
      sprintf (chBuffer, "Betriebsdauer %d Tage, %02d:%02d:%02d.%03d Stunden.", dauer.tage(), dauer.stunden(), dauer.minuten(), dauer.sekunden(),dauer.milliSekunden());
      Serial.println (chBuffer);
      Serial.println ("CPU Temperatur " + String (tempSensor.getTemp(), 2) + " °C.");
      vTaskGetRunTimeStats (chBuffer);
      Serial.println ("CPU Auslastung\nTask\t\tZeit\t\tProzent");
      Serial.print   (chBuffer);
      Serial.println ("Freier Heap\t\t" + String(ESP.getFreeHeap()) + " Bytes");
    }
    else if (strBefehl == "ICUIPADRESSE")
    {
      strECoSIP = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" "));
      strECoSIP.trim();
      Serial.println ();
      Serial.println ("ICUIPADRESSE erfolgreich geändert.");
    }
    else if (strBefehl == "ICUDATENANZEIGE")
    {
      uint8_t numModus = 0;
      numModus = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if ((numModus>=0) && (numModus <= 1))
      {
        numICUPaketeAnzeigen = numModus;
        Serial.println ("ICUDATENANZEIGE erfolgreich geändert.");
      }
      else
      {
        Serial.println ("ICUDATENANZEIGE wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "KONTRAST")
    {
      uint8_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if (numID)
      {
        numKontrast = numID;
        Serial.println ("KONTRAST erfolgreich geändert.");
      }
      else
      {
        Serial.println ("KONTRAST wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "DETLIST")
    {
      if (!anzECoSDetektoren)
      {
         Serial.println ("Es sind keine ECoS Detektoren im System vorhanden.");
      }
      else
      {
        Serial.println ("ECoS Detektoren im System:");
        for (idx = 0; idx < anzECoSDetektoren; idx ++)
        {
          Serial.print (String (arECoSDetektorID [idx]) + " ");
          if ((idx % 5) == 0)
          {
            Serial.println ();
          }
        }
        Serial.println();
      }
    }
    else if (strBefehl == "DETID")
    {
      uint8_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if (numID)
      {
        numDetektorID = numID;
        Serial.println ("DETID erfolgreich geändert.");
      }
      else
      {
        Serial.println ("DETID wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "OLEDZYKLUS")
    {
      uint16_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if (numID)
      {
        numOledZyklus = numID;
        Serial.println ("OLEDZYKLUS erfolgreich geändert.");
      }
      else
      {
        Serial.println ("OLEDZYKLUS wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "PORTID")
    {
      uint8_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if ((numID <= 4) || (numID == 8) || (numID == 12))
      {
        numDetektorPort = numID;
        Serial.println ("PORTID erfolgreich geändert.");
      }
      else
      {
        Serial.println ("PORTID wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "INFO")
    {
      Serial.println ("\n");
      Serial.println (" Informationen zum ESU ECoS / CabControl RailCom Monitor");
      Serial.println ("---------------------------------------------------------");
      Serial.println ("   Version " + versionCode + " vom " + compileDatum);
      Serial.println ("\n   Der Monitor kann wahlweise die Belegungsdaten");
      Serial.println ("   aller durch ECoSDetektoren überwachter Gleisabschnitte");
      Serial.println ("   visualisieren (globales Display) oder aber nur die Belegung");
      Serial.println ("   eines einzelnen Gleisabschnittes (lokales Display).");
      Serial.println ("\n   Dies ist freie Software. Sie darf weitergegeben und/oder");
      Serial.println ("   verändert werden gemäß der Vorgaben der GNU General Public");
      Serial.println ("   License, Version 3 oder neuer, die von der Free Software");
      Serial.println ("   Foundation herausgegeben wurde.");
      Serial.println ("   Eine Version dieser Lizenz liegt dem Quellcode dieser");
      Serial.println ("   Software bei.");
      Serial.println ("\n   Fehlermeldungen und Anregungen bitte auf Github einstellen.");
      Serial.println ();
    }
    else if (strBefehl == "NEUSTART")
    {
      Serial.println ();
      Serial.println ("Neustart in 2 Sekunden.");
      delay (2000);
      ESP.restart ();
    }
    else if (strBefehl == "PARAMETER")
    {
      IPAddress localIP = WiFi.localIP();
      
      Serial.println ();
      Serial.println ("ESU ICU IP       [" + strECoSIP + "]");
      Serial.println ("WLAN SSID        [" + strSSID + "]");
      Serial.println ("WLAN PASSWORT    [" + strPasswort + "]");
      Serial.println ("HOSTNAME         [" + strHostName + "]");
      Serial.println ("HOST IP          [" + localIP.toString() + "]");
      Serial.println ("BETRIEBSMODUS    [" + String (numBetriebsModus) + "]");
      Serial.println ("POVMODUS         [" + String (numPovModus) + "]");
      Serial.println ("KONTRAST         [" + String (numKontrast) + "]");
      Serial.println ("DETEKTOR ID      [" + String (numDetektorID) + "]");
      Serial.println ("DETEKTOR PORT    [" + String (numDetektorPort) + "]");
      Serial.println ("REFRESH          [" + String (numRefreshZyklus) + "]");
      Serial.println ("OLED ZYKLUS      [" + String (numOledZyklus) + "]");
      Serial.println ("ICU DATENANZEIGE [" + String (numICUPaketeAnzeigen) + "]");
      Serial.println ();
    }
    else if (strBefehl == "POWEROFF")
    {
      Serial.println();
      Serial.println("Nach dem Abschalten können keine Befehle mehr ausgeführt werden!");
      beendeICUBenachrichtigungen ();
      esp_deep_sleep_start();
    }
    else if (strBefehl == "POVMODUS")
    {
      uint8_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if ((numID == 1) || (numID == 2))
      {
        numPovModus = numID;
        Serial.println ("POVMODUS erfolgreich geändert.");
      }
      else
      {
        Serial.println ("POVMODUS wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "REFRESHZYKLUS")
    {
      uint16_t numID = 0;
      numID = strBefehlsZeile.substring (strBefehlsZeile.indexOf (" ") + 1).toInt();
      Serial.println ();
      if (numID)
      {
        numRefreshZyklus = numID;
        Serial.println ("REFRESHZYKLUS erfolgreich geändert.");
      }
      else
      {
        Serial.println ("REFRESHZYKLUS wegen Fehleingabe nicht geändert.");
      }
    }
    else if (strBefehl == "SPEICHERN")
    {
      writeNVRAMPrefs ();
      Serial.println ();
      Serial.println ("Parameter erfolgreich im NVRAM gespeichert.");
    }
    else if (strBefehl == "VORGABEWERTE")
    {
      initNVRAMPrefs ();
      readNVRAMPrefs ();
      Serial.println ();
      Serial.println ("Parameter erfolgreich auf Vorgabewerte im NVRAM zurückgesetzt.");
    }
    else
    {
      Serial.println ();
      Serial.print ("Ungültiger Befehl : "); Serial.println (strBefehl);
      Serial.println ();
    }
    //
    // Neues Prompt ausgeben
    //
    if (strBefehl != "TIEFSCHLAFMODUS")
    {
      Serial.print ("...> ");
    }
    strBefehlsZeile  = "";
    befehlAusfuehren = 0;
  }
}  // **** Ende von void behandleSerielleBefehle () ****************

#endif