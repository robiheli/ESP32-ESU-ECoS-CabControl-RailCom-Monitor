// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              esucom.h
// Bearbeiter         rh 
// erste Erstellung   22.10.2026
// letzte Bearbeitung 11.12.2026
// Status             fertig & operational
//
// Diese Datei fasst alles zusammen, was mit der TCP/IP-Kommunikation zwischen ECoS / CabControl und
// Microcontroller Board zusammenhängt.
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

#ifndef _ESUCOM_H
#define _ESUCOM_H

// **************************************************************************************
// Funktion zum Senden von Befehlen an die ECoS / CabControl
//
void sendeBefehl (String cmd) 
{
  ecosClient.print(cmd);
  ecosClient.print("\r\n"); // ECoS verlangt CR+LF
}  // **** Ende von void sendCommand (...) ****************


// **************************************************************************************
// Funktion zum Empfangen von REPLY- und EVENT-Daten der ECoS / CabControl
//
String empfangeECoSDatenpaket ()
{
  String strAntwort = "";
  String strLine = "";

  while (strLine.indexOf ("<END ") < 0)
  {
    strLine = ecosClient.readStringUntil('\n');
    strAntwort += strLine + "\n";
  }
  return (strAntwort);
} // **** Ende von  String empfangeECoSDatenpaket ()  ****************


// **************************************************************************************
// Funktion zum Verbindungsaufbau zur ECoS / CabControl
//
void verbindeMitESUICU () 
{
  Serial.print("Verbinde mit ECoS / CabControl über IP ");
  Serial.print(strECoSIP);
  Serial.print(":");
  Serial.println(ecos_port);

  if (ecosClient.connect(strECoSIP.c_str(), ecos_port)) 
  {
    Serial.println("Erfolgreich mit ECoS / CabControl verbunden!");
    numWiederholung = 0;
    // Kurz warten, bis die ICU ihre Begrüßungsnachricht gesendet hat
    delay(500);
    while(ecosClient.available()) 
    {
      String reply = ecosClient.readStringUntil('\n');
      Serial.println(reply); 
    }
  } 
  else 
  {
    numWiederholung ++;
    if (numWiederholung > 4)
    {
      erfasseICUIP ();
    }
    else
    {
      Serial.println("Verbindung zur ECoS / CabControl fehlgeschlagen. Neuer Versuch in 10 Sekunden...");
      delay (10000);
    }
  }
}  // ****  Ende von void verbindeMitESUICU ()  ****************


// **************************************************************************************
// Funktion zur Abfrage des ECoS / CabControl Systemstatus (GO / STOP)
// Sie sendet "get(1,status)" an die ECoS / CabControl
// Die Antwort hat folgenden Aufbau:
//   <REPLY get(1,status)>
//   1 status[GO]
//   <END 0 (OK)>
// oder 
//   <REPLY get(1,status)>
//   1 status[STOP]
//   <END 0 (OK)>
// Der Rückgabewert ist 0 für STOP, 1 für GO
//
uint8_t anfrageICUSystemStatus()
{
  String strReply = "";
  uint8_t sysState = 0;

  sendeBefehl ("get(1,status)");                // Systemstatus zur Gleisspannung abfragen: GO / STOP
  delay (250);
  strReply = empfangeECoSDatenpaket ();         // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  strReply = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]"));
  if (strReply == "GO")
  {
    sysState = 1;
  }
  return (sysState);
}  // ****  Ende von void anfrageICUSystemStatus ()  ****************


// **************************************************************************************
// Funktion zur Abfrage der Anzahl an ECoS / CabControl angeschlossener ECoS Detekoren
// Sie sendet "get(26,size)" an die ECoS / CabControl.
// Die Antwort hat folgenden Aufbau:
//   <REPLY get(26,size)>
//   26 size[3]
//   <END 0 (OK)>
// Das Ergebnis wird an den Aufrufer zurückgegeben.
//
uint16_t ermittleECoSDetektorAnzahl ()
{
  String strReply = "";
  uint8_t detCnt = 0;

  sendeBefehl ("get(26,size)");                 // Anzahl der aktiven RM Decoder anfordern
  delay (250);
  strReply = empfangeECoSDatenpaket ();         // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  
  strReply = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]"));
  detCnt = strReply.toInt ();
  return (detCnt);
}  // **** Ende von  void ermittleECoSDetektorAnzahl ()  ****************


// **************************************************************************************
// Funktion zur Abfrage der Objekt-IDs der an ECoS / CabControl angeschlossenen ECoS Detektoren
// Sie sendet "queryObjects(26)" an die ECoS / CabControl.
// Die Antwort hat folgenden Aufbau:
//   <REPLY queryObjects(26)>
//   202
//   201
//   204
//   203
//   <END 0 (OK)>
// Die Liste mit den Objekt-IDs wird im global deklarierten Feld arECoSDetecor[] abgelegt
//
void queryECosDetectorList ()
{
  String strReply = "";
  uint16_t idx;

  sendeBefehl ("queryObjects(26)");              // Anzahl der aktiven RM Decoder anfordern
  delay (250);
  strReply = empfangeECoSDatenpaket ();          // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  strReply = strReply.substring (strReply.indexOf("\r") + 1); // Erste Zeile ignorieren

  while (strReply.indexOf("\r") > 0)
  {
    if (!strReply.startsWith ("<END "))
    {
      arECoSDetektorID[idx++] = strReply.substring (0, strReply.indexOf("\r")).toInt ();
    }
    strReply = strReply.substring (strReply.indexOf("\r") + 1);
  }
}  // **** Ende von  void queryECoSDetectorList ()  ****************


// **************************************************************************************
// Funktion zur Abfrage der RailCom Daten eines an ECoS / CabControl angeschlossenen ECoSDetectors
// Sie sendet "get(idN,railcom)" an die ECos / CabControl
// Die Antwort hat bei RailCom fähigen Detectoren folgenden Aufbau :
//   <REPLY get(IDn, railcom)>
//   IDn railcom [0,dcc0,phase0]
//   IDn railcom [1,dcc1,phase1]
//   IDn railcom [2,dcc2,phase2]
//   IDn railcom [3,ddc3,phase3]
//   <END 0 (OK)>
// Bei nicht RailCom fähigen Detectoren hat die Antwort folgenden Aufbau
//   <REPLY get(IDn, railcom)>
//   <END 0 (OK)>
// Die Daten der vier Kanäle werden zurückgeliefert
//
structECoSDetektorDaten ermittleECoSDetektorRailComDaten (uint16_t nID)
{
  String strReply = "";
  structECoSDetektorDaten railComDaten = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};

  sendeBefehl ("get (" + String (nID) + ",railcom)");     // RailCom Daten für Detektor mit Objekt-ID nID anfordern
  delay (250);
  strReply = empfangeECoSDatenpaket ();                   // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  strReply = strReply.substring (strReply.indexOf("\r") + 1); // Erste Zeile ignorieren

  if (strReply.indexOf ("railcom") > 0)
  {
    // Es handelt sich um einen RailCom fähigen Detektor 50094 bzw 50098
    // also entsprechende Daten ID, subID, dccAddr und Phase für jeden der vier Kanäle extrahieren
    railComDaten.port0.detID = strReply.substring (0, strReply.indexOf (" ")).toInt ();
    strReply = strReply.substring (strReply.indexOf ("[") + 1, strReply.length () - 1);
    railComDaten.port0.detSubID = strReply.substring (0, strReply.indexOf(",")).toInt ();
    strReply = strReply.substring (strReply.indexOf (",") + 1);
    railComDaten.port0.dccAddr  = strReply.substring (0, strReply.indexOf(",")).toInt ();
    railComDaten.port0.detPhase = strReply.substring (strReply.indexOf (",") + 1, strReply.length () - 1).toInt ();
    
    strReply = strReply.substring (strReply.indexOf ("\r") + 1);
    railComDaten.port1.detID = strReply.substring (0, strReply.indexOf (" ")).toInt ();
    strReply = strReply.substring (strReply.indexOf ("[") + 1, strReply.length () - 1);
    railComDaten.port1.detSubID = strReply.substring (0, strReply.indexOf(",")).toInt ();
    strReply = strReply.substring (strReply.indexOf (",") + 1);
    railComDaten.port1.dccAddr  = strReply.substring (0, strReply.indexOf(",")).toInt ();
    railComDaten.port1.detPhase = strReply.substring (strReply.indexOf (",") + 1, strReply.length () - 1).toInt ();

    strReply = strReply.substring (strReply.indexOf ("\r") + 1);
    railComDaten.port2.detID = strReply.substring (0, strReply.indexOf (" ")).toInt ();
    strReply = strReply.substring (strReply.indexOf ("[") + 1, strReply.length () - 1);
    railComDaten.port2.detSubID = strReply.substring (0, strReply.indexOf(",")).toInt ();
    strReply = strReply.substring (strReply.indexOf (",") + 1);
    railComDaten.port2.dccAddr  = strReply.substring (0, strReply.indexOf(",")).toInt ();
    railComDaten.port2.detPhase = strReply.substring (strReply.indexOf (",") + 1, strReply.length () - 1).toInt ();

    strReply = strReply.substring (strReply.indexOf ("\r") + 1);
    railComDaten.port3.detID = strReply.substring (0, strReply.indexOf (" ")).toInt ();
    strReply = strReply.substring (strReply.indexOf ("[") + 1, strReply.length () - 1);
    railComDaten.port3.detSubID = strReply.substring (0, strReply.indexOf(",")).toInt ();
    strReply = strReply.substring (strReply.indexOf (",") + 1);
    railComDaten.port3.dccAddr  = strReply.substring (0, strReply.indexOf(",")).toInt ();
    railComDaten.port3.detPhase = strReply.substring (strReply.indexOf (",") + 1, strReply.length () - 1).toInt ();
  }
  return  (railComDaten);
}  // **** Ende von  structRailComDaten ermittleECoSDetektorRailComDaten ()  ****************


// **************************************************************************************
// Funktion zur Ermittlung der über ECoSLink an ECoS / CabControl angeschlossenen ECoSDetector Module
// und Bestimmung der RailCom fähigen ECoS-Detektoren
//
void ermittleECoSDetektorKonfiguration ()
{
  int idx;

  //
  // a. Anzahl angeschlossener ECoS-Detektoren abfragen
  //
  anzECoSDetektoren = ermittleECoSDetektorAnzahl ();
 
  //
  // b. Liste von Objekt-IDs der angeschlossenen ECoS-Detektoren abfragen
  //
  queryECosDetectorList ();
  
  // RailCom Daten der ECoS-Detektoren mit jeweils vier Ports abfragen
  anzECoSDetektorenRailCom = 0;
  for (idx=0; idx < anzECoSDetektoren; idx++)
  {
    structECoSDetektorDaten rcDaten = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};

    rcDaten = ermittleECoSDetektorRailComDaten (arECoSDetektorID[idx]);
    if (rcDaten.port0.detID != 0)
    {
      //
      // RailCom Daten in arRailComData für alle vier Kanäle übernehmen
      //
      arRailComDaten[anzECoSDetektorenRailCom++] = rcDaten.port0;
      arRailComDaten[anzECoSDetektorenRailCom++] = rcDaten.port1;
      arRailComDaten[anzECoSDetektorenRailCom++] = rcDaten.port2;
      arRailComDaten[anzECoSDetektorenRailCom++] = rcDaten.port3;
    }
  }
}  // **** Ende von  void ermittleECoSDetektorKonfiguration ()  ****************


// **************************************************************************************
// Funktion zur Abfrage der Anzahl der im Lok Manager der ECoS / CabControl registrierten Loks
// Sie sendet "get(10,size)" an die ECoS / CabControl.
// Die Antwort hat folgenden Aufbau:
//   <REPLY get(10,size)>
//   10 size[12]
//   <END 0 (OK)>
// Das Ergebnis wird an den Aufrufer zurückgegeben.
//
uint16_t ermittleECoSLokManagerLokAnzahl ()
{
  String strReply = "";

  sendeBefehl ("get(10,size)");                         // Anzahl registrierter Lok Objekte im Lok Manager der ECoS / CabControl anfordern
  delay(250);
  strReply = empfangeECoSDatenpaket ();                 // Liest die komplette Antwort auf den zuvor gesendeten Befehl

  strReply = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]"));
  return (strReply.toInt ());
}  // **** Ende von  ermittleECoSLokManagerLokAnzahl ()  ****************


// **************************************************************************************
// Funktion zur Abfrage einer Liste von Lok-Objekt-IDs bei ECoS / CabControl Lok Manager
// Sie sendet "queryObjects(10)" an die ECos / CabControl
// Die Antwort hat folgenden Aufbau:
//   <REPLY queryObjects(10)>
//   1000
//   1001
//   1003
//   1002
//   1004
//   <END 0 (OK)>
// Die Liste mit den Lok-Objekt-IDs wird im global deklarierten Feld arLokDaten[] abgelegt
//
void ermittleECoSLokManagerLokListe ()
{
  String strReply = "";
  uint16_t idx = 0;

  sendeBefehl ("queryObjects(10)");                        // Liste der IDs registrierter Lok Objekte im Lok Manager der ECoS / CabControl anfordern
  delay (250);
  strReply = empfangeECoSDatenpaket ();                    // Liest die komplette mehrzeilige Antwort auf den zuvor gesendeten Befehl
  strReply = strReply.substring (strReply.indexOf("\r") + 1); // Erste Zeile ignorieren

  while (strReply.indexOf("\r") > 0)
  {
    arLokDaten[idx++].lokID = strReply.substring (0, strReply.indexOf("\r")).toInt ();
    strReply = strReply.substring (strReply.indexOf("\r") + 1);
  }
}  // **** Ende von  void ermittleECoSLokManagerLokListe ()  ****************  


// **************************************************************************************
// Funktion zur Abfrage der Detaildaten einer im Lok Manager registrierten Lokomotive über deren Objekt-ID.
// Sie sendet den Befehl "get(locoID, name, addr, active, dir, realspeed, multi, funcset)" an die ECoS / CabControl.
// Die Antwort hat folgenden Aufbau:
//   <REPLY get(locoID, name, addr, active, dir, realspeed, multi)>
//   locoID name[]
//   locoID addr[]
//   locoID active[]
//   locoID dir[]
//   locoID realspeed[]
//   locoID multi[]
//   locoID funcset[]
//   <END 0 (OK)>
//
structLokDaten ermittleECoSLokManagerLokDaten (uint16_t lokID)
{
  String strReply = "";
  structLokDaten lokDaten = {0,"",0,0,0,0,0};

  sendeBefehl ("get(" + String (lokID) + ",name,addr,dir,active,realspeed,multi,funcset)");  // Lokdaten aus Lok Manager lesen
  delay (250);
  strReply = empfangeECoSDatenpaket ();                       // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  strReply = strReply.substring (strReply.indexOf("\r") + 1); // Erste Zeile ignorieren

  if (strReply.indexOf("\r") > 0)
  {
    lokDaten.lokID = lokID;
    lokDaten.lokName = strReply.substring(strReply.indexOf("[") + 2, strReply.indexOf("]") - 1);
    strReply = strReply.substring(strReply.indexOf("\r") + 1);
  
    lokDaten.dccAddr = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]")).toInt();
    strReply = strReply.substring(strReply.indexOf("\r") + 1);
  
    lokDaten.lokRichtung = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]")).toInt();
    strReply = strReply.substring(strReply.indexOf("\r") + 1);
  
    lokDaten.lokAktiv = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]")).toInt();
    strReply = strReply.substring(strReply.indexOf("\r") + 1);
  
    lokDaten.lokGeschwindigkeit = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]")).toInt();
    strReply = strReply.substring(strReply.indexOf("\r") + 1);
  
    lokDaten.lokVerbund = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]")).toInt();
    strReply = strReply.substring(strReply.indexOf("\r") + 1);

    lokDaten.funcSet = strReply.substring(strReply.indexOf("[") + 1, strReply.indexOf("]"));
  }
  return (lokDaten);
}  // Ende von  structRailComData ermittleECoSLokManagerLokDaten (uint16_t locoID)  ****************  


// **************************************************************************************
// Funktion zur Ermittlung der im Lok Manager der ECoS / CabControl registrierten Loks
// aktuelle Lokinfos werden abgerufen
//
void ermittleECoSLokManagerKonfiguration ()
{  
  uint8_t idx;
  structLokDaten lokDaten = {0,"",0,0,0,0,0};

  anzLoks = ermittleECoSLokManagerLokAnzahl ();
  //
  // Liste der Objekt-IDs der registrierten Loks im Lok Manager der ECoS / CabControl abfragen
  //
  ermittleECoSLokManagerLokListe ();
  //
  // Lokdaten ergänzen
  //
  for (idx = 0; idx < anzLoks; idx++) 
  {
    lokDaten =   ermittleECoSLokManagerLokDaten (arLokDaten[idx].lokID);
    if (lokDaten.lokID == arLokDaten[idx].lokID)
    {
       arLokDaten[idx].lokName = lokDaten.lokName;
       arLokDaten[idx].dccAddr = lokDaten.dccAddr;
       arLokDaten[idx].lokRichtung = lokDaten.lokRichtung;
       arLokDaten[idx].lokAktiv = lokDaten.lokAktiv;
       arLokDaten[idx].lokGeschwindigkeit = lokDaten.lokGeschwindigkeit;
       arLokDaten[idx].lokVerbund = lokDaten.lokVerbund;
       arLokDaten[idx].funcSet = lokDaten.funcSet;
    } 
  }
}  // **** Ende von  void ermittleECoSLokManagerKonfiguration ()  ****************


// **************************************************************************************
// Funktion zur Anforderung dynamischer RailCom Nachrichten bei ECoS / CabControl 
// Sie fordert für folgende Objekte die Event-Benachrichtigung an.
//    1 --> Basis Object ICU, Gleisspannug Go / Stop 
//   10 --> Lok Manager, Lok anlegen / löschen : Lokliste neu erstellen
//  2xx --> ECoS Detektoren : Eintrag in Detektorliste aktualisieren (nur für RailCom fähige Detektoren)
//  3xx --> ECoS Detektoren : Eintrag in Detektorliste aktualisieren (nur für RailCom fähige Detektoren)
// 1xxx --> Loks : Eintrag in Lokliste und Detektorliste aktualisieren
//
void starteICUBenachrichtigungen ()
{
  String strAntwort = "";

  sendeBefehl ("request(1,view,attribute[status])");                           // View beim ECoS / CabControl Basisobjekt zur Event-Benachrichtigung anmelden
  delay(250); 
  strAntwort = empfangeECoSDatenpaket ();                                      // Liest die komplette Antwort auf den zuvor gesendeten Befehl

  sendeBefehl ("request(10,view)");                                            // View beim ECoS / CabControl Lok Manager zur Event-Benachrichtigung anmelden
  delay(250); 
  strAntwort = empfangeECoSDatenpaket ();                                      // Liest die komplette Antwort auf den zuvor gesendeten Befehl

  for (idx = 0; idx < anzECoSDetektoren; idx++)
  {
    sendeBefehl ("request (" + String (arECoSDetektorID[idx]) + ",view,attribute[railcom])");     // bei allen RailCom fähigen Detektoren
    delay(250);
    strAntwort = empfangeECoSDatenpaket ();                                    // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  }

  for (idx = 0; idx < anzLoks; idx++)
  {
    sendeBefehl ("request (" + String (arLokDaten[idx].lokID) + ",view,attribute[name],attribute[addr],attribute[dir],attribute[multi],attribute[realspeed],attribute[funcset])");     // bei allen RailCom fähigen Loks
    delay(250);
    strAntwort = empfangeECoSDatenpaket ();                                    // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  }
}  // Ende von void starteICUBenachrichtigungen ()  ****************

void beendeICUBenachrichtigungen ()
{
  String strAntwort = "";

  for (idx = 0; idx < anzLoks; idx++)
  {
    sendeBefehl ("release(" + String (arLokDaten[idx].lokID) + ",view)");      // bei allen RailCom fähigen Loks
    delay(250);
    strAntwort = empfangeECoSDatenpaket ();                                    // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  }

  for (idx = 0; idx < anzECoSDetektoren; idx++)
  {
    sendeBefehl ("release(" + String (arECoSDetektorID[idx]) + ",view)");      // bei allen RailCom fähigen Detektoren
    delay(250);
    strAntwort = empfangeECoSDatenpaket ();                                    // Liest die komplette Antwort auf den zuvor gesendeten Befehl
  }

  sendeBefehl ("release(10,view)");                                            // View beim ECoS / CabControl Lok Manager zur Event-Benachrichtigung anmelden
  delay(250); 
  strAntwort = empfangeECoSDatenpaket ();                                      // Liest die komplette Antwort auf den zuvor gesendeten Befehl

  sendeBefehl ("release(1,view)");                                             // View beim ECoS / CabControl Lok Manager zur Event-Benachrichtigung anmelden
  delay(250); 
  strAntwort = empfangeECoSDatenpaket ();                                      // Liest die komplette Antwort auf den zuvor gesendeten Befehl

}  // Ende von void beendeICUBenachrichtigungen ()  ****************
#endif