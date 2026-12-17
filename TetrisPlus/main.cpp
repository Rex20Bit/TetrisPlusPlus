#define IMM2D_IMPLEMENTATION
#define IMM2D_SCALE 3

#define IMM2D_WIDTH 200
#define IMM2D_HEIGHT 240

#include "immediate2d.h"
//Libreria per stringa
#include <string>


//MUSICA///////////
#include "musica.h"
///////////////////

const int Righe = 12;
const int Colonne = 6;
const int GrandezzaPredefinita = 20;
static Color DarkRed = MakeColor(40, 0, 0);
static const Color  VeryDarkRed = MakeColor(25, 0, 0);

void DisegnaCella(int x, int y, int bBlock, int hBlock, Color verdeSfondo);
void Blocco1(int hBlock, int bBlock, int xB1, int yB1, Color verdeSfondo, int rotazione);
void Blocco2(int hBlock, int bBlock, int xB2, int yB2, Color verdeSfondo, int rotazione);
void Blocco3(int hBlock, int bBlock, int xB3, int yB3, Color verdeSfondo, int rotazione);
void Blocco4(int hBlock, int bBlock, int xB4, int yB4, Color verdeSfondo, int rotazione);
void Blocco5(int hBlock, int bBlock, int xB5, int yB5, Color verdeSfondo, int rotazione);
void Blocco6(int hBlock, int bBlock, int xB6, int yB6, Color verdeSfondo, int rotazione);
void Blocco7(int hBlock, int bBlock, int xB7, int yB7, Color verdeSfondo, int rotazione);
void BloccoSpeciale(int hBlock, int bBlock, int xB8, int yB8, Color verdeSfondo, int rotazione, Color belVerde);

void DisegnaGriglia(int griglia[Righe][Colonne], int hBlock, int bBlock, Color verdeSfondo);
void OttieniCelle(int tipo, int x, int y, int rot, int size, int cx[4], int cy[4], int& numCelle);
bool PosizioneValida(int tipo, int x, int y, int rot, int size, int griglia[Righe][Colonne]);
void FissaBloccoInGriglia(int tipo, int x, int y, int rot, int size, int griglia[Righe][Colonne]);
void Controlla_RompiRighe(int griglia[Righe][Colonne], int& Punteggio, int& VitaBoss);

void DisegnaBoss_Fase0(int x, int y, int bBlock, int hBlock, Color VeryDarkRed);
void DisegnaBoss_Fase1(int x, int y, int bBlock, int hBlock, Color VeryDarkRed);
void DisegnaBoss_Fase2(int x, int y, int bBlock, int hBlock, Color VeryDarkRed);
void DisegnaBoss_Fase3(int x, int y, int bBlock, int hBlock, Color VeryDarkRed);


void run() {
	srand(time(NULL));
	Image BossFrame = LoadImage("BossImg.png");
	Image Comandi = LoadImage("Comandi.png");


	////ControlloTastoMouse//////////////////////////////
	bool TastoAncoraPremuto = true;
	/////////////////////////////////////////////////////

	//BOSS INIZIALIZZAZIONI E DICHIARAZIONI//////////////////
	int VitaBoss = 2000;

	int PatternPerDistruzione = 0;

	int x = 0; int y = 0;

	int yBoss = IMM2D_HEIGHT - 100;
	bool situazioneA = true;
	bool situazioneB = false;
	int Contatore = 0;
	/////////////////////////////////////////////////////////


	DrawRectangle(IMM2D_WIDTH - 40, 0, 40, 120, Black);

	//assegnamentimentissimo e inizializzazionissima
	int griglia[Righe][Colonne] = { 0 };

	int hBlock = GrandezzaPredefinita;
	int bBlock = GrandezzaPredefinita;

	static const Color verdeSfondo = MakeColor(0, 30, 0);

	int xAttuale = 0, yAttuale = 0;
	bool condizioneNuovoBlocco = true;

	int QualeBlocco = 0;
	int QualeProssimoBlocco = rand() % 7 + 1;
	bool CondizioneProssimoBlocco = true;

	int rotazione = 0;

	int Punteggio = 5000;

	int GrandezzaRettangoloLaterale_e_PuntoBello = IMM2D_WIDTH - 120;
	///////////////////////////////////////////////

	static const Color belVerde = MakeColor(50, 170, 50);
	static const Color soft = MakeColor(150, 150, 150);
	//////SCELTA MUSICA/////////////////////////////////////////////////////
	bool MActive[10] = { false,false,false,false,false,false,false,false,false,false };
	int MA = 0;

	while (true) {
	Music:
		DrawString(0, 0, "SELEZIONE MUSICA", "Arial", 15, White);
		//
		DrawString(0, 60, "- Tetris Basica", "Arial", 10, belVerde);

		DrawString(0, 80, "- Tetris Particolare", "Arial", 10, Cyan);

		DrawString(0, 100, "- Tetris Soft", "Arial", 10, soft);

		DrawString(0, 120, "- Tetris Cool", "Arial", 10, LightBlue);

		DrawString(0, 140, "- Cool Music 1", "Arial", 10, LightGray);

		//
		DrawString(160, IMM2D_HEIGHT - 20, "START", "Arial", 8, White);
		//
		if ((MouseY() >= IMM2D_HEIGHT - 20 && MouseY() <= (IMM2D_HEIGHT - 20) + 8) && (MouseX() >= 160)) {
			if (LeftMousePressed()) {
				FermaMusica();
				goto Inizio;
			}
		}
		//

		if (MouseY() >= 60 && MouseY() <= 70) {
			DrawLine(10, 74, 85, 74, 1, belVerde);
			if (!MActive[0] && LeftMousePressed()) {
				goto Musica1;
			}
		}

		if (MouseY() >= 80 && MouseY() <= 90) {
			DrawLine(10, 94, 107, 94, 1, Cyan);
			if (!MActive[1] && LeftMousePressed()) {
				goto Musica2;
			}
		}

		if (MouseY() >= 100 && MouseY() <= 110) {
			DrawLine(10, 114, 68, 114, 1, soft);
			if (!MActive[2] && LeftMousePressed()) {
				goto Musica3;
			}
		}

		if (MouseY() >= 120 && MouseY() <= 130) {
			DrawLine(10, 134, 71, 134, 1, LightBlue);
			if (!MActive[3] && LeftMousePressed()) {
				goto Musica4;
			}
		}

		if (MouseY() >= 140 && MouseY() <= 150) {
			DrawLine(10, 154, 85, 154, 1, LightGray);
			if (!MActive[4] && LeftMousePressed()) {
				goto Musica5;
			}
		}

		if (MActive[0]) { DrawCircle(90, 70, 3, Blue); }			if (MActive[0]) { DrawCircle(90, 70, 1, DarkGray); }
		if (MActive[1]) { DrawCircle(112, 90, 3, Blue); }			if (MActive[1]) { DrawCircle(112, 90, 1, DarkGray); }
		if (MActive[2]) { DrawCircle(73, 110, 3, Blue); }			if (MActive[2]) { DrawCircle(73, 110, 1, DarkGray); }
		if (MActive[3]) { DrawCircle(76, 130, 3, Blue); }			if (MActive[3]) { DrawCircle(76, 130, 1, DarkGray); }
		if (MActive[4]) { DrawCircle(90, 150, 3, Blue); }			if (MActive[4]) { DrawCircle(90, 150, 1, DarkGray); }

		Wait(90);
		Clear();
	}


Musica1:
	FermaMusica();
	AvviaMusicaSottofondo(L"AudioTetrisBasic.wav");
	for (int i = 0; i < 10; i++) {
		MActive[i] = false;
	}
	MActive[0] = true;
	MA = 1;
	goto Music;

Musica2:
	FermaMusica();
	AvviaMusicaSottofondo(L"AudioTetris1.wav");
	for (int i = 0; i < 10; i++) {
		MActive[i] = false;
	}
	MActive[1] = true;
	MA = 2;
	goto Music;

Musica3:
	FermaMusica();
	AvviaMusicaSottofondo(L"AudioTetris2.wav");
	for (int i = 0; i < 10; i++) {
		MActive[i] = false;
	}
	MActive[2] = true;
	MA = 3;
	goto Music;

Musica4:
	FermaMusica();
	AvviaMusicaSottofondo(L"AudioTetris3.wav");
	for (int i = 0; i < 10; i++) {
		MActive[i] = false;
	}
	MActive[3] = true;
	MA = 4;
	goto Music;

Musica5:
	FermaMusica();
	AvviaMusicaSottofondo(L"CoolMusic1.wav");
	for (int i = 0; i < 10; i++) {
		MActive[i] = false;
	}
	MActive[4] = true;
	MA = 5;
	goto Music;
	///////////////////////////////////////////////////////////////////////


Inizio:
	switch (MA) {
	case 1:
		AvviaMusicaSottofondo(L"AudioTetrisBasic.wav");
		break;
	case 2:
		AvviaMusicaSottofondo(L"AudioTetris1.wav");
		break;
	case 3:
		AvviaMusicaSottofondo(L"AudioTetris2.wav");
		break;
	case 4:
		AvviaMusicaSottofondo(L"AudioTetris3.wav");
		break;
	case 5:
		AvviaMusicaSottofondo(L"CoolMusic1.wav");
		break;
	default:
		AvviaMusicaSottofondo(L"AudioTetrisBasic.wav");
		break;
	}
	//INIZIO CICLO/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	while (true) {

		if (condizioneNuovoBlocco) {
			QualeBlocco = QualeProssimoBlocco;
			rotazione = 0;
			condizioneNuovoBlocco = false;
			xAttuale = 0;
			yAttuale = 0;
			CondizioneProssimoBlocco = true;

			if (!PosizioneValida(QualeBlocco, xAttuale, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
				goto GameOver;
			}
		}

		for (int t = 0; t < 10; t++) {

			//DISEGNO RETTANGOLO RETTANGOLOSISSIMISSIMO e INDICAZIONI///////////////////////////////////////////////
			DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
			DrawImage(IMM2D_WIDTH - ((float)(GrandezzaRettangoloLaterale_e_PuntoBello / 2) * 1.75), 50, Comandi);
			///////////////////////////////////////////////////////////////////////////////////////////////////////


			// Disegna tutti i quadratini già caduti nella griglia
			DisegnaGriglia(griglia, hBlock, bBlock, verdeSfondo);
			//////////////////////////////////////////////////////


			//MovimenTim/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			char tasto = LastKey();

			// SINISTRA
			if (tasto == 'a' || tasto == 'A' || tasto == Left) {
				if (PosizioneValida(QualeBlocco, xAttuale - GrandezzaPredefinita, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
					xAttuale -= GrandezzaPredefinita;
				}
			}

			// DESTRA
			if (tasto == 'd' || tasto == 'D' || tasto == Right) {
				if (PosizioneValida(QualeBlocco, xAttuale + GrandezzaPredefinita, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
					xAttuale += GrandezzaPredefinita;
				}
			}

			// ROTAZIONE
			if (tasto == 'w' || tasto == 'W' || tasto == 'r' || tasto == 'R' || tasto == Up) {
				int prossimaRot = (rotazione + 1) % 4;
				if (PosizioneValida(QualeBlocco, xAttuale, yAttuale, prossimaRot, GrandezzaPredefinita, griglia)) {
					rotazione = prossimaRot;
				}
			}

			// DISCESA VELOCE
			if (tasto == 's' || tasto == 'S' || tasto == Down || tasto == ' ') {
				if (PosizioneValida(QualeBlocco, xAttuale, yAttuale + GrandezzaPredefinita, rotazione, GrandezzaPredefinita, griglia)) {
					yAttuale += GrandezzaPredefinita;
				}
			}

			switch (QualeBlocco) {
			case 1:
				Blocco1(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 2:
				Blocco2(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 3:
				Blocco3(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 4:
				Blocco4(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 5:
				Blocco5(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 6:
				Blocco6(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 7:
				Blocco7(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			}

			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


			// Disegna il PUNTEGGIO //////////////////////////////////////////////////////////////////////////////////////////
			DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////


			//DisegnaProssimoBlocco///////////////////////////////////////////////////////////////////////////////////////////
			if (CondizioneProssimoBlocco) {
				QualeProssimoBlocco = rand() % 7 + 1;
				CondizioneProssimoBlocco = false;
			}


			switch (QualeProssimoBlocco) {
			case 1:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco1(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 2:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco2(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 30, verdeSfondo, 0);
				break;
			case 3:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 4) / 4, (GrandezzaPredefinita * 4) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 4) / 4) - 2, ((GrandezzaPredefinita * 4) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 4) / 4) - 4, ((GrandezzaPredefinita * 4) / 4) - 4, belVerde);
				Blocco3(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 4:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco4(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 5:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco5(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 6:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco6(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 7:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco7(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			}





			//PAUSA/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			DrawRectangle(IMM2D_WIDTH - (GrandezzaRettangoloLaterale_e_PuntoBello / 2 + 25), IMM2D_HEIGHT - 41, 50, 25, White);
			DrawRectangle(IMM2D_WIDTH - ((GrandezzaRettangoloLaterale_e_PuntoBello / 2) + 24), IMM2D_HEIGHT - 40, 48, 23, Red);
			DrawString(IMM2D_WIDTH - ((GrandezzaRettangoloLaterale_e_PuntoBello / 2) + 24), IMM2D_HEIGHT - 37, "PAUSA", "Arial", 10, White);


			if (TastoAncoraPremuto == false &&
				(MouseY() >= IMM2D_HEIGHT - 41 && MouseY() <= (IMM2D_HEIGHT - 41 + 25)) && (MouseX() >= IMM2D_WIDTH - (GrandezzaRettangoloLaterale_e_PuntoBello / 2 + 25))
				&& MouseX() <= IMM2D_WIDTH - (GrandezzaRettangoloLaterale_e_PuntoBello / 2 - 25))
			{

				if (LeftMousePressed()) {
					FermaMusica();
					goto PAUSA;
				}

			}

			if (LeftMousePressed()) {
				TastoAncoraPremuto = true;
			}
			else { TastoAncoraPremuto = false; }
			////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			Wait(50);
			Clear(verdeSfondo);
		}


		// DISCESA AUTOMATICA E CONTROLLO APPOGGIO
		if (PosizioneValida(QualeBlocco, xAttuale, yAttuale + GrandezzaPredefinita, rotazione, GrandezzaPredefinita, griglia)) {
			yAttuale += GrandezzaPredefinita;
		}
		else {
			// 1) Salva i singoli quadratini del pezzo nella griglia
			FissaBloccoInGriglia(QualeBlocco, xAttuale, yAttuale, rotazione, GrandezzaPredefinita, griglia);

			// 2) Controlla se ci sono righe piene e le rompe
			Controlla_RompiRighe(griglia, Punteggio, VitaBoss);

			condizioneNuovoBlocco = true;
		}

		if (Punteggio >= 5000 && Punteggio <= 5500) {
			goto BossBattle;
		}
	}

GameOver:
	FermaMusica();
	//MUSICA/////////////////////////////////////
	AvviaMusicaSottofondo(L"MusicaGameOver1.wav");
	/////////////////////////////////////////////

	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 23, "GAME", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "OVER", "Arial", 14, Red);
	Wait(750);

	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	Wait(750);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 23, "GAME", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "OVER", "Arial", 14, Red);
	Wait(750);

	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	Wait(750);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 23, "GAME", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "OVER", "Arial", 14, Red);
	Wait(750);
	FermaMusica();
	Wait(10000);
	CloseWindow();








PAUSA:

	FermaMusica();
	AvviaMusicaSottofondo(L"musica_attesa.wav");
	while (true) {
		Clear();
		DrawString(0, 0, "Clicca ENTER per ricominciare", "Arial", 10, White);

		char tasto = LastKey();
		if (tasto == Enter) {
			FermaMusica();
			goto Inizio;
		}
		Wait(90);
	}








	//--------------------------------"BossBattle"--------------------------------

BossBattle:

	FermaMusica();
	Clear(Black);
	//MUSICA/////////////////////////////////////
	AvviaMusicaSottofondo(L"Tetris++BossBattle1.wav");
	/////////////////////////////////////////////
	Wait(2000);



	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	DrawImage(IMM2D_WIDTH - ((float)(GrandezzaRettangoloLaterale_e_PuntoBello / 2) * 1.75), 50, Comandi);
	DrawString(120 / 2 - 35, (IMM2D_HEIGHT / 2) - 23, "TETRIS", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "BOSS", "Arial", 14, Red);
	Wait(750);

	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	DrawImage(IMM2D_WIDTH - ((float)(GrandezzaRettangoloLaterale_e_PuntoBello / 2) * 1.75), 50, Comandi);
	Wait(750);
	DrawString(120 / 2 - 35, (IMM2D_HEIGHT / 2) - 23, "TETRIS", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "BOSS", "Arial", 14, Red);
	Wait(750);

	Clear(DarkRed);
	DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
	DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
	DrawImage(IMM2D_WIDTH - ((float)(GrandezzaRettangoloLaterale_e_PuntoBello / 2) * 1.75), 50, Comandi);
	Wait(750);
	DrawString(120 / 2 - 35, (IMM2D_HEIGHT / 2) - 23, "TETRIS", "Arial", 14, Red);
	DrawString(120 / 2 - 28, (IMM2D_HEIGHT / 2) - 1, "BOSS", "Arial", 14, Red);
	Wait(750);

	//DISEGNO BOSS
	Clear(DarkRed);
	Wait(1000);
	x = 0; y = 0;
	DisegnaBoss_Fase0(x, y, bBlock, hBlock, VeryDarkRed);

	Wait(1750);
	Clear(DarkRed);
	DisegnaBoss_Fase1(x, y, bBlock, hBlock, VeryDarkRed);

	Wait(1750);
	Clear(DarkRed);
	DisegnaBoss_Fase2(x, y, bBlock, hBlock, VeryDarkRed);

	Wait(1750);
	Clear(DarkRed);
	DisegnaBoss_Fase3(x, y, bBlock, hBlock, VeryDarkRed);

	Wait(1750);
	Clear(DarkRed);

	/*FermaMusica();
	//MUSICA/////////////////////////////////////
	AvviaMusicaSottofondo(L"Tetris++BossBattle1.wav");
	/////////////////////////////////////////////
	*/
	yBoss = IMM2D_HEIGHT - 100;
	situazioneA = true;
	situazioneB = false;
	Contatore = 0;

	while (true) {
		if (condizioneNuovoBlocco) {
			QualeBlocco = QualeProssimoBlocco;
			rotazione = 0;
			condizioneNuovoBlocco = false;
			xAttuale = 0;
			yAttuale = 0;
			CondizioneProssimoBlocco = true;

			if (!PosizioneValida(QualeBlocco, xAttuale, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
				goto GameOver;
			}
		}

		for (int t = 0; t < 10; t++) {

			//DISEGNO RETTANGOLO RETTANGOLOSISSIMISSIMO e INDICAZIONI///////////////////////////////////////////////
			DrawRectangle(120, 0, GrandezzaRettangoloLaterale_e_PuntoBello, IMM2D_HEIGHT, Black);
			DrawImage(IMM2D_WIDTH - ((float)(GrandezzaRettangoloLaterale_e_PuntoBello / 2) * 1.75), 50, Comandi);
			///////////////////////////////////////////////////////////////////////////////////////////////////////


			// Disegna tutti i quadratini già caduti nella griglia
			DisegnaGriglia(griglia, hBlock, bBlock, verdeSfondo);
			//////////////////////////////////////////////////////


			//MovimenTim/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			char tasto = LastKey();

			// SINISTRA
			if (tasto == 'a' || tasto == 'A' || tasto == Left) {
				if (PosizioneValida(QualeBlocco, xAttuale - GrandezzaPredefinita, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
					xAttuale -= GrandezzaPredefinita;
				}
			}

			// DESTRA
			if (tasto == 'd' || tasto == 'D' || tasto == Right) {
				if (PosizioneValida(QualeBlocco, xAttuale + GrandezzaPredefinita, yAttuale, rotazione, GrandezzaPredefinita, griglia)) {
					xAttuale += GrandezzaPredefinita;
				}
			}

			// ROTAZIONE
			if (tasto == 'w' || tasto == 'W' || tasto == 'r' || tasto == 'R' || tasto == Up) {
				int prossimaRot = (rotazione + 1) % 4;
				if (PosizioneValida(QualeBlocco, xAttuale, yAttuale, prossimaRot, GrandezzaPredefinita, griglia)) {
					rotazione = prossimaRot;
				}
			}

			// DISCESA VELOCE
			if (tasto == 's' || tasto == 'S' || tasto == Down || tasto == ' ') {
				if (PosizioneValida(QualeBlocco, xAttuale, yAttuale + GrandezzaPredefinita, rotazione, GrandezzaPredefinita, griglia)) {
					yAttuale += GrandezzaPredefinita;
				}
			}

			switch (QualeBlocco) {
			case 1:
				Blocco1(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 2:
				Blocco2(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 3:
				Blocco3(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 4:
				Blocco4(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 5:
				Blocco5(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 6:
				Blocco6(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 7:
				Blocco7(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione);
				break;
			case 8:
				BloccoSpeciale(hBlock, bBlock, xAttuale, yAttuale, verdeSfondo, rotazione, belVerde);
			}

			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


			// Disegna il PUNTEGGIO //////////////////////////////////////////////////////////////////////////////////////////
			DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 40, 0, std::to_string(Punteggio).c_str(), "Arial", 11, White);
			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////


			//DisegnaProssimoBlocco///////////////////////////////////////////////////////////////////////////////////////////
			if (CondizioneProssimoBlocco) {
				QualeProssimoBlocco = rand() % 8 + 1;
				//if (QualeProssimoBlocco == 8) {
				//}
				CondizioneProssimoBlocco = false;
			}


			switch (QualeProssimoBlocco) {
			case 1:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco1(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 2:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco2(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 30, verdeSfondo, 0);
				break;
			case 3:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 4) / 4, (GrandezzaPredefinita * 4) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 4) / 4) - 2, ((GrandezzaPredefinita * 4) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 4) / 4) - 4, ((GrandezzaPredefinita * 4) / 4) - 4, belVerde);
				Blocco3(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 4:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco4(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 5:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco5(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 6:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco6(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 7:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 5) / 4, (GrandezzaPredefinita * 5) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 5) / 4) - 2, ((GrandezzaPredefinita * 5) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 5) / 4) - 4, ((GrandezzaPredefinita * 5) / 4) - 4, belVerde);
				Blocco7(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, 0);
				break;
			case 8:
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 45, 20, (GrandezzaPredefinita * 3) / 4, (GrandezzaPredefinita * 3) / 4, belVerde);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 46, 21, ((GrandezzaPredefinita * 3) / 4) - 2, ((GrandezzaPredefinita * 3) / 4) - 2, DarkGray);
				DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 47, 22, ((GrandezzaPredefinita * 3) / 4) - 4, ((GrandezzaPredefinita * 3) / 4) - 4, Yellow);
				BloccoSpeciale(hBlock / 4, bBlock / 4, GrandezzaRettangoloLaterale_e_PuntoBello + 50, 25, verdeSfondo, rotazione, belVerde);
			}



			//BOSS FRAME e VITA////////////////////////////////////////////////////////////////////////////////////////////////////////////
			DrawImage(GrandezzaRettangoloLaterale_e_PuntoBello + 50, yBoss, BossFrame);

			DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 50, IMM2D_HEIGHT - 25, 60, 10, White);
			DrawRectangle(GrandezzaRettangoloLaterale_e_PuntoBello + 51, IMM2D_HEIGHT - 24, (VitaBoss / 34), 8, Red);
			DrawString(GrandezzaRettangoloLaterale_e_PuntoBello + 51, IMM2D_HEIGHT - 25, (std::to_string(VitaBoss) + " HP").c_str(), "Arial", 6, White);
			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




			Contatore++;
			if (Contatore >= 5) {
				Contatore = 0;

				if (situazioneA) {
					if (yBoss >= (IMM2D_HEIGHT - 95)) {
						situazioneA = false;
						situazioneB = true;
					}
					else { yBoss++; }
				}

				if (situazioneB) {
					if (yBoss <= (IMM2D_HEIGHT - 105)) {
						situazioneB = false;
						situazioneA = true;
					}
					else { yBoss--; }
				}

			}

			if (VitaBoss <= 0) {
				AvviaMusicaSottofondo(L"EmotionalDamage.wav");
				Wait(3500);
				Punteggio += 3000;
				goto MorteBoss1;
			}

			Wait(20);
			Clear(DarkRed);
		}


		// DISCESA AUTOMATICA E CONTROLLO APPOGGIO
		if (PosizioneValida(QualeBlocco, xAttuale, yAttuale + GrandezzaPredefinita, rotazione, GrandezzaPredefinita, griglia)) {
			yAttuale += GrandezzaPredefinita;
		}
		else {
			// 1) Salva i singoli quadratini del pezzo nella griglia
			FissaBloccoInGriglia(QualeBlocco, xAttuale, yAttuale, rotazione, GrandezzaPredefinita, griglia);

			// 2) Controlla se ci sono righe piene e le rompe e Toglie vita al bossolus
			Controlla_RompiRighe(griglia, Punteggio, VitaBoss);

			condizioneNuovoBlocco = true;
		}
	}




MorteBoss1:
	FermaMusica();
	Clear();
	AvviaMusicaSottofondo(L"MorteBoss1.wav");
	DisegnaBoss_Fase0(x, y, bBlock, hBlock, VeryDarkRed);
	Wait(1000);
	Clear();
	DisegnaBoss_Fase3(x, y, bBlock, hBlock, VeryDarkRed);
	Wait(1000);
	Clear();
	DisegnaBoss_Fase0(x, y, bBlock, hBlock, VeryDarkRed);
	Wait(1000);
	Clear();

	for (int i = 0; i < 50; i++) {
		x = 40;
		y = 40;

		PatternPerDistruzione = 0;

		for (int r = 0; r < 6; r++) {

			PatternPerDistruzione++;
			for (int c = 0; c < 6; c++) {
				PatternPerDistruzione++;
				if (PatternPerDistruzione != RandomInt(1, 6) && PatternPerDistruzione != RandomInt(7, 12) && PatternPerDistruzione != RandomInt(13, 18) && PatternPerDistruzione != RandomInt(19, 24) && PatternPerDistruzione != RandomInt(25, 36)) {
					DrawRectangle(x, y, bBlock, hBlock, Black);
					DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
					DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
				}
				y += 20;
			}
			y = 40;

			x += 20;
		}


		Wait(110);
		Clear();
	}
	Wait(3000);
	QualeProssimoBlocco = rand() % 7 + 1;
	goto Inizio;
}

















//----FUNZIONI----/////////////////////////////////////////////////////////////////////////////////////////////////////

void FissaBloccoInGriglia(int tipo, int x, int y, int rot, int size, int griglia[Righe][Colonne]) {
	int cx[4], cy[4], n;
	OttieniCelle(tipo, x, y, rot, size, cx, cy, n);

	for (int i = 0; i < n; i++) {
		int col = cx[i] / size;
		int riga = cy[i] / size;
		if (riga >= 0 && riga < Righe && col >= 0 && col < Colonne) {
			griglia[riga][col] = 1;
		}
	}
}

void Controlla_RompiRighe(int griglia[Righe][Colonne], int& Punteggio, int& VitaBoss) {
	// Scorre dal basso (Righe - 1) verso l'alto (0)
	for (int r = Righe - 1; r >= 0; r--) {
		bool piena = true;
		for (int c = 0; c < Colonne; c++) {
			if (griglia[r][c] == 0) {
				piena = false;
				break;
			}
		}

		if (piena) {
			if (Punteggio < 5000 || Punteggio >= 6000) {
				Punteggio += 100;
			}
			else { VitaBoss -= 100; }
			// Fa scendere tutte le righe superiori di 1 posto
			for (int y = r; y > 0; y--) {
				for (int c = 0; c < Colonne; c++) {
					griglia[y][c] = griglia[y - 1][c];
				}
			}
			// Svuota la riga più in alto
			for (int c = 0; c < Colonne; c++) {
				griglia[0][c] = 0;
			}
			// Ricontrolla la stessa riga 'r' perché ora contiene quella scesa dall'alto
			r++;
		}
	}
}





void DisegnaGriglia(int griglia[Righe][Colonne], int hBlock, int bBlock, Color verdeSfondo) {
	for (int r = 0; r < Righe; r++) {
		for (int c = 0; c < Colonne; c++) {
			if (griglia[r][c] == 1) {
				DisegnaCella(c * bBlock, r * hBlock, bBlock, hBlock, verdeSfondo);
			}
		}
	}
}

bool PosizioneValida(int tipo, int x, int y, int rot, int size, int griglia[Righe][Colonne]) {
	int cx[4], cy[4], n;
	OttieniCelle(tipo, x, y, rot, size, cx, cy, n);

	for (int i = 0; i < n; i++) {
		if (cx[i] < 0 || cx[i] + size > 120 || cy[i] + size > IMM2D_HEIGHT) {
			return false;
		}
		int col = cx[i] / size;
		int riga = cy[i] / size;
		if (griglia[riga][col] == 1) {
			return false;
		}
	}
	return true;
}




void DisegnaCella(int x, int y, int bBlock, int hBlock, Color verdeSfondo) {
	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, verdeSfondo);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
}



//-//-

void Blocco1(int hBlock, int bBlock, int xB1, int yB1, Color verdeSfondo, int rotazione) {
	if (rotazione == 0) {
		DisegnaCella(xB1, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock * 2, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock * 2, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 1) {
		DisegnaCella(xB1 + bBlock, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock, yB1 + hBlock * 2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1, yB1 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 2) {
		DisegnaCella(xB1, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock * 2, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 3) {
		DisegnaCella(xB1, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1 + bBlock, yB1, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1, yB1 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB1, yB1 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
}

void Blocco2(int hBlock, int bBlock, int xB2, int yB2, Color verdeSfondo, int rotazione) {
	if (rotazione % 2 == 0) {
		DisegnaCella(xB2, yB2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB2 + bBlock, yB2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB2 + bBlock * 2, yB2, bBlock, hBlock, verdeSfondo);
	}
	else {
		DisegnaCella(xB2, yB2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB2, yB2 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB2, yB2 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
}

void Blocco3(int hBlock, int bBlock, int xB3, int yB3, Color verdeSfondo, int rotazione) {
	DisegnaCella(xB3, yB3, bBlock, hBlock, verdeSfondo);
	DisegnaCella(xB3 + bBlock, yB3, bBlock, hBlock, verdeSfondo);
	DisegnaCella(xB3, yB3 + hBlock, bBlock, hBlock, verdeSfondo);
	DisegnaCella(xB3 + bBlock, yB3 + hBlock, bBlock, hBlock, verdeSfondo);
}


void Blocco4(int hBlock, int bBlock, int xB4, int yB4, Color verdeSfondo, int rotazione) {
	if (rotazione == 0) {
		DisegnaCella(xB4, yB4, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock, yB4, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock * 2, yB4, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 1) {
		DisegnaCella(xB4 + bBlock, yB4, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock, yB4 + hBlock * 2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4, yB4, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 2) {
		DisegnaCella(xB4 + bBlock*2, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4+bBlock*2, yB4, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 3) {
		DisegnaCella(xB4, yB4 + hBlock*2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4, yB4 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4, yB4, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB4 + bBlock, yB4 + hBlock*2, bBlock, hBlock, verdeSfondo);
	}
}

void Blocco5(int hBlock, int bBlock, int xB5, int yB5, Color verdeSfondo, int rotazione) {
	if (rotazione == 0) {
		DisegnaCella(xB5, yB5, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock * 2, yB5, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 1) {
		DisegnaCella(xB5 + bBlock, yB5, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5 + hBlock * 2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 2) {
		DisegnaCella(xB5 + bBlock * 2, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 3) {
		DisegnaCella(xB5, yB5 + hBlock * 2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5, yB5, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB5 + bBlock, yB5 + hBlock, bBlock, hBlock, verdeSfondo);
	}
}

void Blocco6(int hBlock, int bBlock, int xB6, int yB6, Color verdeSfondo, int rotazione) {
	if (rotazione == 0) {
		DisegnaCella(xB6, yB6, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock * 2, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 1) {
		DisegnaCella(xB6 + bBlock, yB6, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6, yB6 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 2) {
		DisegnaCella(xB6 + bBlock * 2, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6, yB6, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 3) {
		DisegnaCella(xB6, yB6 + hBlock * 2, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB6 + bBlock, yB6, bBlock, hBlock, verdeSfondo);
	}
}

void Blocco7(int hBlock, int bBlock, int xB7, int yB7, Color verdeSfondo, int rotazione) {
	if (rotazione == 0) {
		DisegnaCella(xB7, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock * 2, yB7, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 1) {
		DisegnaCella(xB7, yB7, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 2) {
		DisegnaCella(xB7, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock * 2, yB7, bBlock, hBlock, verdeSfondo);
	}
	else if (rotazione == 3) {
		DisegnaCella(xB7, yB7, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7, yB7 + hBlock, bBlock, hBlock, verdeSfondo);
		DisegnaCella(xB7 + bBlock, yB7 + hBlock * 2, bBlock, hBlock, verdeSfondo);
	}
}


void BloccoSpeciale(int hBlock, int bBlock, int xB8, int yB8, Color verdeSfondo, int rotazione, Color belVerde) {
	DisegnaCella(xB8, yB8, bBlock, hBlock, verdeSfondo);
}











void OttieniCelle(int tipo, int x, int y, int rot, int size, int cx[4], int cy[4], int& numCelle) {
	if (tipo == 1) {
		numCelle = 4;
		if (rot == 0) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
			cx[3] = x + size * 2; cy[3] = y + size;
		}
		else if (rot == 1) {
			cx[0] = x + size; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size * 2;
		}
		else if (rot == 2) {
			cx[0] = x; cy[0] = y;
			cx[1] = x; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size;
			cx[3] = x + size * 2; cy[3] = y + size;
		}
		else {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x; cy[2] = y + size;
			cx[3] = x; cy[3] = y + size * 2;
		}
	}
	else if (tipo == 2) {
		numCelle = 3;
		if (rot % 2 == 0) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
		}
		else {
			cx[0] = x; cy[0] = y;
			cx[1] = x; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size * 2;
		}
	}
	else if (tipo == 3) {
		numCelle = 4;
		cx[0] = x; cy[0] = y;
		cx[1] = x + size; cy[1] = y;
		cx[2] = x; cy[2] = y + size;
		cx[3] = x + size; cy[3] = y + size;
	}
	else if (tipo == 4) {
		numCelle = 4;
		if (rot == 0) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
			cx[3] = x; cy[3] = y + size;
		}
		else if (rot == 1) {
			cx[0] = x + size; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y;
		}
		else if (rot == 2) {
			cx[0] = x + size * 2; cy[0] = y + size;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size;
			cx[3] = x + size * 2; cy[3] = y;
		}
		else {
			cx[0] = x; cy[0] = y;
			cx[1] = x; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size * 2;
			cx[3] = x + size; cy[3] = y + size * 2;
		}
	}
	else if (tipo == 5) {
		numCelle = 4;
		if (rot == 0) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
			cx[3] = x + size; cy[3] = y + size;
		}
		else if (rot == 1) {
			cx[0] = x + size; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size;
		}
		else if (rot == 2) {
			cx[0] = x + size * 2; cy[0] = y + size;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size;
			cx[3] = x + size; cy[3] = y;
		}
		else {
			cx[0] = x; cy[0] = y;
			cx[1] = x; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size * 2;
			cx[3] = x + size; cy[3] = y + size;
		}
	}
	else if (tipo == 6) {
		numCelle = 4;
		if (rot == 0) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y + size;
			cx[3] = x + size; cy[3] = y + size;
		}
		else if (rot == 1) {
			cx[0] = x + size; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size;
		}
		else if (rot == 2) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y + size;
			cx[3] = x + size; cy[3] = y + size;
		}
		else if (rot == 3) {
			cx[0] = x + size; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size;
		}
	}
	else if (tipo == 7) {
		numCelle = 4;
		if (rot == 0) {
			cx[0] = x; cy[0] = y + size;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
			cx[3] = x + size; cy[3] = y + size;
		}
		else if (rot == 1) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size;
		}
		else if (rot == 2) {
			cx[0] = x; cy[0] = y + size;
			cx[1] = x + size; cy[1] = y;
			cx[2] = x + size * 2; cy[2] = y;
			cx[3] = x + size; cy[3] = y + size;
		}
		else if (rot == 3) {
			cx[0] = x; cy[0] = y;
			cx[1] = x + size; cy[1] = y + size;
			cx[2] = x + size; cy[2] = y + size * 2;
			cx[3] = x; cy[3] = y + size;
		}
	}

	else if (tipo == 8) {
		numCelle = 1;
		cx[0] = x; cy[0] = y;
	}
}



















void DisegnaBoss_Fase0(int x, int y, int bBlock, int hBlock, Color DarkRed) {
	//1
	x = 40;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//2






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//3






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//4






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//5






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//6






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
}









void DisegnaBoss_Fase1(int x, int y, int bBlock, int hBlock, Color DarkRed) {
	//1
	x = 40;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//2






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//3






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle((x+(bBlock/2))-1, y + 1, 2, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//4






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//5






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//6






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
}






void DisegnaBoss_Fase2(int x, int y, int bBlock, int hBlock, Color DarkRed) {
	//1
	x = 40;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//2






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//3






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle((x + (bBlock / 2)) - 1, y + 1, 2, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle((x + (bBlock / 2)) - 1, y + 1, 2, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//4






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//5






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//6






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
}







void DisegnaBoss_Fase3(int x, int y, int bBlock, int hBlock, Color DarkRed) {
	//1
	x = 40;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = 40;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//2






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle(x + bBlock - 1, y + 1, 1, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle(x, y + 1, 1, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//3






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle((x + (bBlock / 2)) - 1, y + 1, 2, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, VeryDarkRed);

	DrawRectangle((x + (bBlock / 2)) - 1, y + 1, 2, hBlock - 2, Blue);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//4






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//5






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
	//6






	x = 40;
	y += hBlock;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);


	x += bBlock;
	y = y;

	DrawRectangle(x, y, bBlock, hBlock, Black);
	DrawRectangle(x + 1, y + 1, bBlock - 2, hBlock - 2, DarkRed);
	DrawRectangle(x + 2, y + 2, bBlock - 4, hBlock - 4, Black);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////