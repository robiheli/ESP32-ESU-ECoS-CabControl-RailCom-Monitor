// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              webhandler.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 15.12.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// Funktionen zur Anzeige von HTML Seiten und deren Datenverarbeitung  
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

#ifndef WEBHANDLER_H
#define WEBHANDLER_H

// **************************************************************************************
// Behandlungsroutine für Start- und Folgeseiten
//
void handleHome(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData)
{
  String strSeite = HOME_PAGE;
  
  strSeite.replace("%STYLES_CSS%", STYLES_CSS);

  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleHome (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die obligatorische "Info über ..." Seite
//
void handleInfo(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData)
{
  String strSeite = INFO_PAGE;
  
  strSeite.replace ("%STYLES_CSS%", STYLES_CSS);
  strSeite.replace ("%VERSION%", versionCode);
  strSeite.replace ("%BUILDDATE%", compileDatum);
  
  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleInfo (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die Seite zur Parameteranpassung
//
void handleConfig(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) 
{
  String strSeite = CONFIG_PAGE;
  String strOption;

  IPAddress localIP = WiFi.localIP();
  int rssi = WiFi.RSSI();

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  strSeite.replace("%ICUIPADRESSE%", strECoSIP);
  strSeite.replace("%IPADRESSE%", localIP.toString());
  strSeite.replace("%MACADRESSE%", WiFi.macAddress());
  strSeite.replace("%WLANSSID%", WiFi.SSID());
  strSeite.replace("%WLANRSSI%", String  (WiFi.RSSI()));
  strSeite.replace("%HOSTNAME%", strHostName);
  
  strSeite.replace("%DISPLAYKONTRAST%", String(numKontrast));

  //
  // Listenauswahl für den Betriebsmodus vorbesetzen
  //
  if (numBetriebsModus == MODUSGLOBAL)
  {   
    strOption = "selected";  
  } 
  else 
  {
    strOption = "";
  }
  strSeite.replace("%MODUSGLOBAL%", strOption);

 if (numBetriebsModus == MODUSDETEKTOR)
  {   
    strOption = "selected";  
  } 
  else 
  {
    strOption = "";
  }
  strSeite.replace("%MODUSDETECTOR%", strOption);
 
  if (numBetriebsModus == MODUSLOKAL)
  {
    strOption = "selected";
  }
  else
  {
    strOption = "";
  }
  strSeite.replace("%MODUSLOKAL%", strOption);

  if (numPovModus == POVMODUSFS)
  {
    strOption = "selected";
  }
  else
  {
    strOption = "";
  }
  strSeite.replace("%POVMODUSFS%", strOption);

  if (numPovModus == POVMODUSVIEW)
  {
    strOption = "selected";
  }
  else
  {
    strOption = "";
  }
  strSeite.replace("%POVMODUSVIEW%", strOption);

  strSeite.replace("%DETEKTORID%", String (numDetektorID));
  strSeite.replace("%DETEKTORPORT%", String (numDetektorPort));
  strSeite.replace("%REFRESHZYKLUS%", String (numRefreshZyklus));
  strSeite.replace("%OLEDZYKLUS%", String (numOledZyklus));
  strSeite.replace("%ICUDATEN%", String (numICUPaketeAnzeigen));

  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleConfig (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die Anzeige von RailCom Daten im Webinterface.
//
void handleDisplay(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) 
{
  String strSeite = DISPLAY_PAGE;
  String strOption;
  String strHelp;
  uint8_t idx = 0;
  uint8_t idx1 = 0;
  char buffer [64];
  structLokDaten lokDaten = {0,"",0,0,0,0,0};

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  strSeite.replace("%REFRESHCYCLE%", String ((float) numRefreshZyklus / 1000.0));

  switch (numBetriebsModus) 
  {
    case MODUSGLOBAL:
    {
      strOption = "aller ECoS Detektoren";
      break;
    }
    case MODUSDETEKTOR:
    {
      strOption = "eines ECoS Detektors";
      break;
    }
    case MODUSLOKAL:
    {
      strOption = "eines Gleisabschnitts";
      break;
    }
  }
  strSeite.replace("%RAILCOMMODUS%", strOption);
  
  strOption =       "Det Pt   Adr MT FR AR  Tfz   V Name<br>";
  switch (numBetriebsModus)
  {
    case MODUSGLOBAL:
    {
      for (int idx=0; idx < anzECoSDetektorenRailCom; idx++)
      {
        lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);

        sprintf (buffer, "%3d %2d %5d %2d %2d %2d %4d %3d '", arRailComDaten[idx].detID, arRailComDaten[idx].detSubID, arRailComDaten[idx].dccAddr, 
                 lokDaten.lokVerbund, lokDaten.lokRichtung, arRailComDaten[idx].detPhase, lokDaten.lokID, lokDaten.lokGeschwindigkeit);
        strOption.concat (buffer);
        strOption.concat (lokDaten.lokName);
        strOption.concat ("'");
        strOption.concat("<br>");
      }
      break;
    }
    case MODUSDETEKTOR:
    {
     	while (idx < anzECoSDetektorenRailCom)
      {
        if (arRailComDaten[idx].detID == numDetektorID)
        {
          break;
        }
        idx++;
      } 
      for (int idx1 = 0; idx1 < 4; idx1++)
      {
        lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);

        sprintf (buffer, "%3d %2d %5d %2d %2d %2d %4d %3d '", arRailComDaten[idx].detID, arRailComDaten[idx].detSubID, arRailComDaten[idx].dccAddr, 
                 lokDaten.lokVerbund, lokDaten.lokRichtung, arRailComDaten[idx].detPhase, lokDaten.lokID, lokDaten.lokGeschwindigkeit);
        strOption.concat (buffer);
        strOption.concat (lokDaten.lokName);
        strOption.concat ("'");
        strOption.concat("<br>");
        idx++;
      }
      break;
    }
    case MODUSLOKAL:
    {
      idx = 0;
      while (idx < anzECoSDetektorenRailCom)
      {
        if ((arRailComDaten[idx].detID == numDetektorID) && (arRailComDaten[idx].detSubID == numDetektorPort))
        {
          break;
        }
        idx++;
      } 
      lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);
      
      sprintf (buffer, "%3d %2d %5d %2d %2d %2d %4d %3d '", arRailComDaten[idx].detID, arRailComDaten[idx].detSubID, arRailComDaten[idx].dccAddr, 
               lokDaten.lokVerbund, lokDaten.lokRichtung, arRailComDaten[idx].detPhase, lokDaten.lokID, lokDaten.lokGeschwindigkeit);
      strOption.concat (buffer);
      strOption.concat (lokDaten.lokName);
      strOption.concat ("'");
      break;
    }
  }
  strOption.replace (" ", "&nbsp;");
  strSeite.replace("%RAILCOMDATA%", strOption);
  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleDisplay (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur grafischen Anzeige von RailComDaten im Web Interface
//
void handleGrafik (WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) 
{
  String strSeite = GRAFIK_PAGE;
  uint8_t idx = 0;
  structLokDaten lokDaten = {0,"",0,0,0,0,0,""};
  String strTok = "";
  
  //
  // Der überwachte Gleisabschnitt wird durch numDetektorID und numDetektorPort identifiziert, 
  // also Daten aus dem entsprechenden Listeneintrag extrahieren.
  //
  idx = 0;
  while (idx < anzECoSDetektorenRailCom)
  {
    if ((arRailComDaten[idx].detID == numDetektorID) && (arRailComDaten[idx].detSubID == numDetektorPort))
    {
      break;
    }
    idx++;
  }
  //
  // Lokdaten holen
  //
  if ((idx < anzECoSDetektorenRailCom) && (arRailComDaten[idx].dccAddr > 0))
  {
    lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);
  }    

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  strSeite.replace("%REFRESHCYCLE%", String ((float) numRefreshZyklus / 1000.0));
  strSeite.replace("%DETID%", String(numDetektorID));
  strSeite.replace("%PORTID%", String(numDetektorPort));
  
  if ((arRailComDaten[idx].dccAddr > 0) && (numICUAktiv != STATUSSTOP))
  {
    strSeite.replace("%LOKNAME%", lokDaten.lokName);

  	if (numPovModus == 1)
	  {
      strSeite.replace("%LOKICON%", lokDaten.lokRichtung ? iconLokRueck : iconLokVor);
    } else 	if (numPovModus == 2)
   	{
      strSeite.replace("%LOKICON%", lokDaten.lokRichtung ? iconLokRueckRev : iconLokVorRev);
    }
    strSeite.replace("%GESCHWINDIGKEIT%", String (lokDaten.lokGeschwindigkeit));

    strSeite.replace("%LOKID%", String (lokDaten.lokID));
    strSeite.replace("%DCCADDR%", String (lokDaten.dccAddr));
    strSeite.replace("%VERBUND%", (lokDaten.lokVerbund == 0) ? "keine " : "");
    strSeite.replace("%PHASE%", (arRailComDaten[idx].detPhase == 0) ? "in Phase" : "gegen Phase");
    strSeite.replace("%POVMODUS%", (numPovModus == 1) ? "fahrzeugbezogener PoV" : "betrachterbezogener PoV");
    //
    // Stati der Funktionstasten, soweit übermittelt, aktualisieren.
    // Es werden max. 32 Funktionstasten unterstützt
    // 
    for (idx = 0; idx < 32; idx++)
    {
      strTok = "%F" + String (idx) + "CHK%";
      if (lokDaten.funcSet.length() > idx)
      {
        strSeite.replace (strTok, (lokDaten.funcSet[idx] != '0') ? "checked" : "");
      }
    }
  }
  else
  {
    strSeite.replace("%LOKNAME%", (numICUAktiv == STATUSSTOP) ? "Gleisspannung STOP" : "kein RailCom");

    strSeite.replace("%LOKICON%", iconLokIdle);
    strSeite.replace("%GESCHWINDIGKEIT%", "---");
  
    strSeite.replace("%LOKID%", "----");
    strSeite.replace("%DCCADDR%", "-----");
    strSeite.replace("%VERBUND%", "keine " );
    strSeite.replace("%PHASE%", "./.");
    strSeite.replace("%POVMODUS%", (numPovModus == 1) ? "fahrzeugbezogener PoV" : "betrachterbezogener PoV");
    //
    // Stati der Funktionstasten, soweit übermittelt, aktualisieren.
    // Es werden max. 32 Funktionstasten unterstützt
    // 
    for (idx = 0; idx < 32; idx++)
    {
      strTok = "%F" + String (idx) + "CHK%";
      strSeite.replace (strTok, "checked disabled");
    }
  }
  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleGrafik (...)  ****************


// **************************************************************************************
// Behandlungsroutine für den HTML-Fehler "404 - Page not found"
//
void handleError(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData)
{
  String strSeite = NOT_FOUND_PAGE_DEFAULT;

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);

  server.sendResponse(client, strSeite.c_str());
}  // **** Ende von  void handleError (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur Signalisierung des erfolgreichen Abschlusses von Parameter-
// änderungen.
//
void handleChange (WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String strSeite = CHANGE_PAGE;
  String strData = jsonData;
  String strArgument;
  
  //
  // Parameter aus JSONData extrahieren
  //
  strECoSIP = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  strData = strData.substring(strData.indexOf("&") + 1);
  strHostName = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  strData = strData.substring(strData.indexOf("&") + 1);
  
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numKontrast = strArgument.toInt();

  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numBetriebsModus = strArgument.toInt();
 
  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numPovModus = strArgument.toInt();
  
  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numDetektorID = strArgument.toInt();

  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numDetektorPort = strArgument.toInt();

  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numRefreshZyklus = strArgument.toFloat();
  
  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numOledZyklus = strArgument.toInt();

  strData = strData.substring(strData.indexOf("&") + 1);
  strArgument = strData.substring(strData.indexOf("=") + 1, strData.indexOf("&"));
  numICUPaketeAnzeigen = strArgument.toInt();
  
  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, strSeite.c_str());

  writeNVRAMPrefs ();
}  // **** Ende von  void handleChange (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur Anzeige des System-Neustarts im Web-Interface
//
void handleNeustart(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) 
{
  String strSeite = RESET_PAGE;

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, strSeite.c_str());
  delay (2000);
  
  ESP.restart();
}  // **** Ende von  void handleNeustart (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur Durchführung des Ausschaltevorganges im Web-Interface
//
void handleAusschalten(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) 
{
  String strSeite = POWEROFF_PAGE;

  strSeite.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, strSeite.c_str());
  delay (2000);
  beendeICUBenachrichtigungen();
  esp_deep_sleep_start();
}  // **** Ende von  void handleSchlafModus (...)  ****************

#endif