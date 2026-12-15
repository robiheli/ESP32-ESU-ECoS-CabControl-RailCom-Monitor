// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              datadisp.h
// Bearbeiter         rh 
// erste Erstellung   24.10.2026
// letzte Bearbeitung 15.12.2026
// Status             fertig && operational
//
// Diese Datei fasst alles zusammen, was mit der Ausgabe von Text- bzw. Grafikdaten auf
// dem OLED-Display zusammenhängt.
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

#ifndef _DATADISP
#define _DATADISP

//
// Dampfloksymbol Schlot nach rechts gerichtet
//
uint8_t iconLok [] PROGMEM =    
{ 
	0b00111111, 0b11111110, 0b00000000, 0b00000000, 0b00000000,
	0b00011111, 0b11111110, 0b00000000, 0b00000011, 0b11110000,
	0b00001000, 0b01000100, 0b00000010, 0b00000011, 0b11110000,
	0b00001000, 0b01000100, 0b00000111, 0b00000001, 0b11100000,
	0b00001000, 0b01000100, 0b11000111, 0b00000000, 0b11000000,
	0b00001000, 0b01000100, 0b11000111, 0b00000000, 0b11000000,
	0b00001000, 0b01000100, 0b11000111, 0b00000000, 0b11000000,
	0b00001000, 0b01000111, 0b11111111, 0b11111111, 0b11110000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11111000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11111000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11111000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11111000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11110010,
	0b00000111, 0b11110000, 0b01110000, 0b01110000, 0b01111110,
	0b00000000, 0b11100111, 0b00100111, 0b00100111, 0b00110010,
	0b00000000, 0b11001000, 0b10001000, 0b10001000, 0b10000000,
	0b00000000, 0b10010000, 0b01010000, 0b01010000, 0b01000000,
	0b00000000, 0b00010011, 0b11111111, 0b11111111, 0b01000000,
	0b00000000, 0b00010000, 0b01010000, 0b01010000, 0b01000000,
	0b00000000, 0b00001000, 0b10001000, 0b10001000, 0b10000000,
	0b00000000, 0b00000111, 0b00000111, 0b00000111, 0b00000000 
};

//
// Dampfloksymbol Schlot nach links gerichtet
//
uint8_t iconLokRev [] PROGMEM = 
{ 
	0b00000000, 0b00000000, 0b00000000, 0b01111111, 0b11111100,
	0b00001111, 0b11000000, 0b00000000, 0b01111111, 0b11111000,
	0b00001111, 0b11000000, 0b01000000, 0b00100010, 0b00010000,
	0b00000111, 0b10000000, 0b11100000, 0b00100010, 0b00010000,
	0b00000011, 0b00000000, 0b11100011, 0b00100010, 0b00010000,
	0b00000011, 0b00000000, 0b11100011, 0b00100010, 0b00010000,
	0b00000011, 0b00000000, 0b11100011, 0b00100010, 0b00010000,
	0b00001111, 0b11111111, 0b11111111, 0b11100010, 0b00010000,
	0b00011111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00011111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00011111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00011111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00011111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b00001111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b01001111, 0b11111111, 0b11111111, 0b11111111, 0b11110000,
	0b01111110, 0b00001110, 0b00001110, 0b00001111, 0b11100000,
	0b01001100, 0b11100100, 0b11100100, 0b11100111, 0b00000000,
	0b00000001, 0b00010001, 0b00010001, 0b00010011, 0b00000000,
	0b00000010, 0b00001010, 0b00001010, 0b00001001, 0b00000000,
	0b00000010, 0b01111111, 0b11111111, 0b11001000, 0b00000000,
	0b00000010, 0b00001010, 0b00001010, 0b00001000, 0b00000000,
	0b00000001, 0b00010001, 0b00010001, 0b00010000, 0b00000000,
	0b00000000, 0b11100000, 0b11100000, 0b11100000, 0b00000000
};

//
// Phasenpfeil nach rechts gerichtet
//
uint8_t iconPhaseRechts [] PROGMEM =    
{
	0b00000000, 0b00000001, 0b11000000,
	0b00000000, 0b00000000, 0b11100000,
	0b00000000, 0b00000000, 0b01110000,
	0b00000000, 0b00000000, 0b00111000,
	0b00000000, 0b00000000, 0b00011100,
	0b11111111, 0b11111111, 0b11111110,
	0b11111111, 0b11111111, 0b11111111
};

//
// Phasenpfeil nach links gerichtet
//
uint8_t iconPhaseLinks [] PROGMEM =    
{
	0b00000011, 0b10000000, 0b00000000,
	0b00000111, 0b00000000, 0b00000000,
	0b00001110, 0b00000000, 0b00000000,
	0b00011100, 0b00000000, 0b00000000,
	0b00111000, 0b00000000, 0b00000000,
	0b01111111, 0b11111111, 0b11111111,
	0b11111111, 0b11111111, 0b11111111
};

//
// Hinweis Icon: Ausrufezeichen im Dreieck mit Spitze oben
// 					
uint8_t iconHinweis [] PROGMEM =
{ 
	0b00000000, 0b00000000, 0b11000000, 0b00000000, 0b00000000,
	0b00000000, 0b00000001, 0b11100000, 0b00000000, 0b00000000,
	0b00000000, 0b00000001, 0b11100000, 0b00000000, 0b00000000,
	0b00000000, 0b00000011, 0b11110000, 0b00000000, 0b00000000,
	0b00000000, 0b00000111, 0b11111000, 0b00000000, 0b00000000,
	0b00000000, 0b00000111, 0b00111000, 0b00000000, 0b00000000,
  0b00000000, 0b00001111, 0b00111100, 0b00000000, 0b00000000,
  0b00000000, 0b00001110, 0b00011100, 0b00000000, 0b00000000,
	0b00000000, 0b00011100, 0b11001110, 0b00000000, 0b00000000,
	0b00000000, 0b00111100, 0b11001111, 0b00000000, 0b00000000,
	0b00000000, 0b00111000, 0b11000111, 0b00000000, 0b00000000,
	0b00000000, 0b01111000, 0b11000111, 0b10000000, 0b00000000,
	0b00000000, 0b11110000, 0b11000011, 0b11000000, 0b00000000,
	0b00000000, 0b11100000, 0b11000001, 0b11000000, 0b00000000,
	0b00000001, 0b11100000, 0b11000001, 0b11100000, 0b00000000,
	0b00000001, 0b11000000, 0b11000000, 0b11100000, 0b00000000,
	0b00000011, 0b11000000, 0b11000000, 0b01110000, 0b00000000,
	0b00000111, 0b10000000, 0b11000000, 0b01111000, 0b00000000,
	0b00000111, 0b00000000, 0b00000000, 0b00111000, 0b00000000,
	0b00001111, 0b00000000, 0b00000000, 0b00111100, 0b00000000,
  0b00001110, 0b00000000, 0b11000000, 0b00011110, 0b00000000,
  0b00011100, 0b00000001, 0b11100000, 0b00001110, 0b00000000,
  0b00111100, 0b00000001, 0b11100000, 0b00001111, 0b00000000,
  0b00111000, 0b00000000, 0b11000000, 0b00000111, 0b00000000,
	0b01111000, 0b00000000, 0b00000000, 0b00000011, 0b10000000,
	0b11111111, 0b11111111, 0b11111111, 0b11111111, 0b11000000,
	0b11111111, 0b11111111, 0b11111111, 0b11111111, 0b11000000,
	0b01111111, 0b11111111, 0b11111111, 0b11111111, 0b10000000
};


// **************************************************************************************
// Funktion zur Info-Anzeige beim Systemstart.
// 
void startMeldungAnzeigen()
{
  display.clearDisplay ();      
  display.setTextSize (1);
	display.setTextColor (WHITE);
	display.println ("ESU ECoS/CabControl");
	display.println ("RailCom Monitor");
	display.println ("Version " + versionCode);
	display.println ("vom " + compileDatum);
	display.display ();
}  // **** Ende von  void startMeldungAnzeigen ()  ****************


// **************************************************************************************
// Funktion zur Anzeige des Status Stop, also Gleisspannung aus
//
void boosterStopAnzeigen ()
{
  display.clearDisplay();      
  display.setTextSize(2);
	display.setTextColor(WHITE);

  display.drawBitmap(8, 3, iconHinweis, 40, 28, SSD1306_WHITE);
  
	display.setCursor(50, 10);
	display.println("Stop");
	display.display();
}  // **** Ende von  void boosterStopAnzeigen ()  ****************


// **************************************************************************************
// Funktion zur Anzeige der ECoS Detektor Info auf dem OLED-Display:
// [ID, Port]
// 
void detektorInfoAnzeigen (uint16_t detID, uint8_t subID)
{
  display.clearDisplay();      
  display.setTextSize(2);
	display.setTextColor(WHITE);
	display.setCursor(36, 10);
	display.println("[" + String(detID) + "," + String(subID) + "]");
	display.display();
}  // **** Ende von  void detektorInfoAnzeigen ()  ****************



// **************************************************************************************
// Funktion zur Anzeige der RailCom Daten der vier überwachten Gleisabschnitte eines ECoS Detektors
// auf dem OLED-Display.
// 
void detektorRailComAnzeigen (uint16_t detID) 
{
	String strHelp = "";
	uint8_t idx  = 0;
	uint8_t idx1 = 0;
	structLokDaten lokDaten = {0,"",0,0,0,0,0};

  char buffer [256];
	//
	// passenden ECoS Detektor aus Liste heraussuchen.
	//
	while (idx < anzECoSDetektorenRailCom)
	{
		if (arRailComDaten[idx].detID == detID)
		{
			break;
		}
		idx++;
	} 
  display.clearDisplay();      
  display.setTextSize(1);
	display.setTextColor(WHITE);
	for (idx1=0; idx1 < 4; idx1++)
	{	
		//
		// Lokdaten lesen, sofern dccAddr != 0 ist
		//
		lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);

		strHelp = "";
		sprintf (buffer, "%3d %1d %5d %1d %1d %1d %3d @", 
											arRailComDaten[idx].detID, arRailComDaten[idx].detSubID, arRailComDaten[idx].dccAddr, 
											lokDaten.lokVerbund, lokDaten.lokRichtung, arRailComDaten[idx].detPhase, 
											lokDaten.lokGeschwindigkeit);
		strHelp.concat (buffer);
		display.setCursor(0, 8*idx1);
		display.print (strHelp);
		idx++;
  }	
	display.display();
}  // **** Ende von  void detectorRailComAnzeigen (...)  ****************


// **************************************************************************************
// Funktion zur grafischen Anzeige der RailCom Daten eines belegten Blocks auf dem OLED-Display.
// 
void railComGrafikAnzeigen (uint16_t dccAddr, uint8_t Phase, uint8_t Richtung, uint8_t Geschwindigkeit, uint8_t Verbund)
{
  display.clearDisplay();     
  //
	// Loksymbol darstellen
	// Schlot rechts --> Fahrtrichtung vorwärts
	// Schlot links  --> Fahrtrichtung rückwärts
	// bei eingestelltem PoV Modus 2 werden die Symbole gespiegelt dargestellt
	//
	if (numPovModus == 1)
	{
	  display.drawBitmap(0, 0, Richtung ? iconLokRev : iconLok, 40, 23, SSD1306_WHITE);
	}
  else 	if (numPovModus == 2)
	{
	  display.drawBitmap(0, 0, Richtung ? iconLok : iconLokRev, 40, 23, SSD1306_WHITE);

    //
		// Merker für PoV setzen
		//
		display.drawLine (2, 20, 3, 20, WHITE);
		display.drawLine (1, 21, 4, 21, WHITE);
		display.drawLine (1, 21, 4, 21, WHITE);
		display.drawLine (2, 23, 3, 23, WHITE);
	}
 
	//
	// Aufgleisrichtung darstellen
	// in Phase --> Pfeil nach rechts
	// gegen Phase --> Pfeil nach links
	//
	display.drawBitmap(8, 25, Phase ? iconPhaseLinks : iconPhaseRechts, 24, 7, SSD1306_WHITE);

  display.setTextSize(2);
	display.setTextColor(WHITE);

  //
	// DCC Adresse ausgeben
	// Der Appendix signalisiert, ob es sich um eine kurze Adresse (s), lange Adresse (l) oder Adresse 
	// einer Mehrfachtraktion (c) handelt.
	//
	display.setCursor(44,0);
	if (Verbund > 0)
	{
		// kurze DCC Adresse der Mehrfachtraktion
		{
			display.printf("%5d c", dccAddr);
		}
	} 
	else if ((dccAddr < 127) && (dccAddr))
	{
		// kurze DCC Adresse
		{
			display.printf("%5d s", dccAddr);
		}
	}
	else if (dccAddr > 127)
	{
		// lange DCC Adresse
		display.printf("%5d l", dccAddr);
	}
  else
	{
		display.print(" --- ");
	}
	//
	// Geschwindigkeit ausgeben
	//
	display.setCursor(40,18);
	display.printf("%3d", Geschwindigkeit);
	display.setCursor(80,18);
	display.print("km/h");

	display.display();
}  // **** Ende von  void railComGrafikAnzeigen (...)  ****************


// **************************************************************************************
// Funktion zur grafischen Anzeige eines unbelegten Blocks auf dem OLED-Display.
// Es wird "Kein RailCom" angezeigt.
// 
void keinRailComAnzeigen ()
{
	display.clearDisplay();     
  display.setTextSize(2);
	display.setTextColor(WHITE);
	display.setCursor(42,1);
	display.print("Kein");
	display.setCursor(28,17);
	display.print("RailCom");
	display.display();
}  // **** Ende von  void keinRailComAnzeigen (...)  ****************


// **************************************************************************************
// Funktion zur zyklischen Aktualisierung der OLED Anzeige
//
void oledAnzeigeAktualisieren ()
{
  if (numICUAktiv == STATUSSTOP)
  {
    boosterStopAnzeigen ();
  }
  else
  {
    switch (numBetriebsModus)
    {
      default:                  
      case MODUSGLOBAL:          // Belegungszustand aller überwachten Gleisabschnitte anzeigen
      {
        if (idxDsp >= anzECoSDetektorenRailCom)
        {
          //
          // zurück zum Anfang der Liste gehen
          //
          idxDsp = 0;
        }
        if (numAnzeigenWechsel == OLEDANZEIGEDETEKTORINFO)
        {
          //
          // Detektorinfo anzeigen [2xx,Port]
          //
          detektorInfoAnzeigen (arRailComDaten[idxDsp].detID, arRailComDaten[idxDsp].detSubID);
          if (millis () - zeitMarke > numOledZyklus)
          {
            numAnzeigenWechsel = OLEDANZEIGEGRAFIK;
            zeitMarke = millis ();
          }
        }
        else
        {
          //
          // grafische Belegtanzeige oder "No RailCom"
          //
          if ((idx < anzECoSDetektorenRailCom) && (arRailComDaten[idxDsp].dccAddr > 0))
          {
            structLokDaten lokDaten = holeLokDaten (arRailComDaten[idxDsp].dccAddr);
            railComGrafikAnzeigen (lokDaten.dccAddr, arRailComDaten[idxDsp].detPhase, lokDaten.lokRichtung, lokDaten.lokGeschwindigkeit, lokDaten.lokVerbund);
          }
          else
          {
            keinRailComAnzeigen();
          }
          if (millis () - zeitMarke > numOledZyklus)
          {
            idxDsp++;
            numAnzeigenWechsel = OLEDANZEIGEDETEKTORINFO;
            zeitMarke = millis ();
          }
        }
        break;
      }
      case MODUSDETEKTOR:
      {
        //
        // Der gewählte ECoS Detektor wird durch numDetektorID identifiziert, 
        // also Daten aus dem entsprechenden Listeneintrag extrahieren und anzeigen.
        //
        idx = 0;
        while (idx < anzECoSDetektorenRailCom)
        {
          if (arRailComDaten[idx].detID == numDetektorID)
          {
            break;
          }
          idx++;
        }

        if (numAnzeigenWechsel == OLEDANZEIGEDETEKTORINFO)
        {
          //
          // Detektorinfo anzeigen [2xx,Port]
          //
          detektorInfoAnzeigen (arRailComDaten[idx + (idxDsp % 4)].detID, arRailComDaten[idx + (idxDsp % 4)].detSubID);
          if (millis () - zeitMarke > numOledZyklus)
          {
            numAnzeigenWechsel = OLEDANZEIGEGRAFIK;
            zeitMarke = millis ();
          }
        }
        else
        {
          //
          // grafische Belegtanzeige oder "No RailCom"
          //
          if ((idx < anzECoSDetektorenRailCom) && (arRailComDaten[idx + (idxDsp % 4)].dccAddr > 0))
          {
            structLokDaten lokDaten = holeLokDaten (arRailComDaten[idx + (idxDsp % 4)].dccAddr);
            railComGrafikAnzeigen (lokDaten.dccAddr, arRailComDaten[idx + (idxDsp % 4)].detPhase, lokDaten.lokRichtung, lokDaten.lokGeschwindigkeit, lokDaten.lokVerbund);
          }
          else
          {
            keinRailComAnzeigen();
          }
          if (millis () - zeitMarke > numOledZyklus)
          {
            idxDsp++;
						if (idxDsp == 4)
						{
							idxDsp = 0;
						}
            numAnzeigenWechsel = OLEDANZEIGEDETEKTORINFO;
            zeitMarke = millis ();
          }
        }
        break;
      }
      case MODUSLOKAL:           // Belegungszustand eines überwachten Gleisabschnittes anzeigen
      {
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
        if ((idx < anzECoSDetektorenRailCom) && (arRailComDaten[idx].dccAddr > 0))
        {
          structLokDaten lokDaten = holeLokDaten (arRailComDaten[idx].dccAddr);
          railComGrafikAnzeigen (arRailComDaten[idx].dccAddr, arRailComDaten[idx].detPhase, lokDaten.lokRichtung, lokDaten.lokGeschwindigkeit, lokDaten.lokVerbund);
        }
        else
        {
          keinRailComAnzeigen();
        }
        break;
      }
    }
  }
}  // **** Ende von  void oledAnzeigeAktualisieren (...)  ****************

#endif