// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              webhandler.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 07.12.2026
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
void handleHome(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = HOME_PAGE;
  
  response.replace("%STYLES_CSS%", STYLES_CSS);

  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleHome (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die obligatorische "Info über ..." Seite
//
void handleInfo(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = INFO_PAGE;
  
  response.replace ("%STYLES_CSS%", STYLES_CSS);
  response.replace ("%VERSION%", versionCode);
  response.replace ("%BUILDDATE%", compileDatum);
  
  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleInfo (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die Seite zur Parameteranpassung
//
void handleConfig(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = CONFIG_PAGE;
  String strOption;

  IPAddress localIP = WiFi.localIP();
  int rssi = WiFi.RSSI();

  response.replace("%STYLES_CSS%", STYLES_CSS);
  response.replace("%ICUIPADRESSE%", strECoSIP);
  response.replace("%IPADRESSE%", localIP.toString());
  response.replace("%MACADRESSE%", WiFi.macAddress());
  response.replace("%WLANSSID%", WiFi.SSID());
  response.replace("%WLANRSSI%", String  (WiFi.RSSI()));
  response.replace("%HOSTNAME%", strHostName);
  
  response.replace("%DISPLAYKONTRAST%", String(numKontrast));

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
  response.replace("%MODUSGLOBAL%", strOption);

 if (numBetriebsModus == MODUSDETEKTOR)
  {   
    strOption = "selected";  
  } 
  else 
  {
    strOption = "";
  }
  response.replace("%MODUSDETECTOR%", strOption);
 
  if (numBetriebsModus == MODUSLOKAL)
  {
    strOption = "selected";
  }
  else
  {
    strOption = "";
  }
  response.replace("%MODUSLOKAL%", strOption);

  response.replace("%DETEKTORID%", String (numDetektorID));
  response.replace("%DETEKTORPORT%", String (numDetektorPort));
  response.replace("%REFRESHZYKLUS%", String (numRefreshZyklus));
  response.replace("%OLEDZYKLUS%", String (numOledZyklus));
  response.replace("%ICUDATEN%", String (numICUPaketeAnzeigen));

  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleConfig (...)  ****************


// **************************************************************************************
// Behandlungsroutine für die Anzeige von RailCom Daten im Webinterface.
//
void handleDisplay(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = DISPLAY_PAGE;
  String strOption;
  String strHelp;
  uint8_t idx = 0;
  uint8_t idx1 = 0;
  char buffer [64];
  structLokDaten lokDaten = {0,"",0,0,0,0,0};

  response.replace("%STYLES_CSS%", STYLES_CSS);
  response.replace("%REFRESHCYCLE%", String ((float) numRefreshZyklus / 1000.0));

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
  response.replace("%RAILCOMMODUS%", strOption);
  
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
  response.replace("%RAILCOMDATA%", strOption);
  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleDisplay (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur grafischen Anzeige von RailComDaten im Web Interface
//
void handleGrafik (WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = GRAFIK_PAGE;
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

  response.replace("%STYLES_CSS%", STYLES_CSS);
  response.replace("%REFRESHCYCLE%", String ((float) numRefreshZyklus / 1000.0));
  response.replace("%DETID%", String(numDetektorID));
  response.replace("%PORTID%", String(numDetektorPort));
  
  if ((arRailComDaten[idx].dccAddr > 0) && (numICUAktiv != STATUSSTOP))
  {
    response.replace("%LOKNAME%", lokDaten.lokName);

    response.replace("%LOKICON%", lokDaten.lokRichtung ? iconLokRueck : iconLokVor);
    response.replace("%GESCHWINDIGKEIT%", String (lokDaten.lokGeschwindigkeit));

    response.replace("%LOKID%", String (lokDaten.lokID));
    response.replace("%DCCADDR%", String (lokDaten.dccAddr));
    response.replace("%VERBUND%", (lokDaten.lokVerbund == 0) ? "keine " : "");
    response.replace("%PHASE%", (arRailComDaten[idx].detPhase == 0) ? "in Phase" : "gegen Phase");
    //
    // Stati der Funktionstasten, soweit übermittelt, aktualisieren.
    // Es werden max. 32 Funktionstasten unterstützt
    // 
    for (idx = 0; idx < 32; idx++)
    {
      strTok = "%F" + String (idx) + "CHK%";
      if (lokDaten.funcSet.length() > idx)
      {
        response.replace (strTok, (lokDaten.funcSet[idx] != '0') ? "checked" : "");
      }
    }
  }
  else
  {
    response.replace("%LOKNAME%", (numICUAktiv == STATUSSTOP) ? "Gleisspannung STOP" : "kein RailCom");

    response.replace("%LOKICON%", iconLokIdle);
    response.replace("%GESCHWINDIGKEIT%", "---");

    response.replace("%LOKID%", "----");
    response.replace("%DCCADDR%", "-----");
    response.replace("%VERBUND%", "keine " );
    response.replace("%PHASE%", "./.");
    //
    // Stati der Funktionstasten, soweit übermittelt, aktualisieren.
    // Es werden max. 32 Funktionstasten unterstützt
    // 
    for (idx = 0; idx < 32; idx++)
    {
      strTok = "%F" + String (idx) + "CHK%";
      response.replace (strTok, "checked disabled");
    }
  }
  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleGrafik (...)  ****************


// **************************************************************************************
// Behandlungsroutine für den HTML-Fehler "404 - Page not found"
//
void handleError(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = NOT_FOUND_PAGE_DEFAULT;

  response.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, response.c_str());
}  // **** Ende von  void handleError (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur Signalisierung des erfolgreichen Abschlusses von Parameter-
// änderungen.
//
void handleChange (WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = CHANGE_PAGE;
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
  
  response.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, response.c_str());

  writeNVRAMPrefs ();
}  // **** Ende von  void handleChange (...)  ****************


// **************************************************************************************
// Behandlungsroutine zur Anzeige des System-Neustarts im Web-Interface
//
void handleNeustart(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  String response = RESET_PAGE;

  response.replace("%STYLES_CSS%", STYLES_CSS);
  server.sendResponse(client, response.c_str());
  delay (2000);
  ESP.restart();
}  // **** Ende von  void handleNeustart (...)  ****************

#endif