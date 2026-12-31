/*
	snake-raylib.c : le snake, dans une fenetre, d'apres snake.c (ncurses)

	Fleches : diriger	ESPACE : pause	ENTREE : rejouer	ECHAP : quitter
	./snake-raylib triche : on traverse les murs et son propre corps

	Un fruit vaut de 1 a 9 points, et le serpent grandit d'autant.
	Il prend la couleur du dernier fruit mange.
*/

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define VERSION	"Version raylib 1.0"

#define NBLIG	24		/* taille de la grille */
#define NBCOL	40
#define CASE	20		/* taille d'une case, en pixels */
#define MARGE	10
#define HAUT	50		/* bandeau du score */
#define LARGEUR	(NBCOL * CASE + 2 * MARGE)
#define HAUTEUR	(HAUT + NBLIG * CASE + MARGE)

#define FICHIER_DES_SCORES	"score-raylib.hi"
#define PASSE_MURAILLE	"triche"
#define ENCRYPTION_KEY	42

#define NB_MANGER_AU_DEPART	20
#define DELAI_DEPART	100	/* millisecondes entre deux pas */
#define DELAI_MIN	50
#define MAXTOUCHES	3	/* touches gardees d'avance */
#define FREQ	22050		/* echantillons par seconde, pour les sons */

#define ATTENTE	0		/* etats du jeu */
#define JEU	1
#define PAUSE	2
#define PERDU	3

struct S_uneCellule	{
	int	ligne,colonne;
	struct S_uneCellule	*suiv;
	};

static struct S_uneCellule	*tete,*queue;	/* de la queue vers la tete */
static int	grille[NBLIG][NBCOL];		/* 0, ou la valeur du fruit */
static int	dirLigne,dirColonne;
static int	touches[MAXTOUCHES],nbTouches;
static int	grandir;			/* cases qui restent a ajouter */
static int	score,nbMangees,meilleurScore,meilleurAmanger;
static int	triche,nouveauRecord,couleurDuSnake;
static Sound	sonManger,sonPerdu;

/* couleurs des fruits, de 1 a 9 ; la premiere est celle du serpent au depart */
static Color	couleurs[10] = {
	{ 60,60,60,255 },
	{ 230,41,55,255 },{ 255,130,0,255 },{ 225,180,0,255 },
	{ 120,190,20,255 },{ 0,140,60,255 },{ 0,170,190,255 },
	{ 0,110,230,255 },{ 110,60,200,255 },{ 215,50,170,255 }
	};

/* ------------------------------ les records ------------------------------ */

static void	encrypt_decrypt(str)
char *str;
{
int	i;

for(i = 0;str[i] != '\0';i ++)
	str[i] ^= ENCRYPTION_KEY;
}

static void	lectureScoreDansFichier()
{
FILE	*file;
char	buffer[256];

file = fopen(FICHIER_DES_SCORES,"r");
if(file == NULL)
	return;
if(fgets(buffer,sizeof(buffer),file) != NULL)	{
	encrypt_decrypt(buffer);
	sscanf(buffer,"Score:%d,NB Manger:%d",&meilleurScore,&meilleurAmanger);
	}
fclose(file);
}

static void	ecrireScoreDansFichier()
{
FILE	*file;
char	buffer[256];

snprintf(buffer,sizeof(buffer),"Score:%d,NB Manger:%d\n",meilleurScore,meilleurAmanger);
encrypt_decrypt(buffer);
file = fopen(FICHIER_DES_SCORES,"w");
if(file == NULL)
	return;
fputs(buffer,file);
fclose(file);
}

/* ------------------------------- le serpent ------------------------------ */

static void	ajouterEnTete(ligne,colonne)
int ligne,colonne;
{
struct S_uneCellule	*cellule;

cellule = (struct S_uneCellule *) malloc(sizeof(struct S_uneCellule));
if(cellule == NULL)
	exit(1);
cellule->ligne = ligne;
cellule->colonne = colonne;
cellule->suiv = NULL;
if(tete == NULL)
	queue = cellule;
else
	tete->suiv = cellule;
tete = cellule;
}

static void	supprimerQueue()
{
struct S_uneCellule	*auxi;

auxi = queue;
queue = queue->suiv;
if(queue == NULL)
	tete = NULL;
free(auxi);
}

static void	libererSnake()
{
while(queue != NULL)
	supprimerQueue();
}

static int	surLeSnake(ligne,colonne)
int ligne,colonne;
{
struct S_uneCellule	*cellule;

for(cellule = queue;cellule != NULL;cellule = cellule->suiv)
	if(cellule->ligne == ligne && cellule->colonne == colonne)
		return(1);
return(0);
}

/* genere n fruits dans des cases libres, au hasard */
static void	genererDuManger(n)
int n;
{
int	ligne,colonne,essais;

for(essais = 0;n > 0 && essais < 20000;essais ++)	{
	ligne = GetRandomValue(0,NBLIG - 1);
	colonne = GetRandomValue(0,NBCOL - 1);
	if(grille[ligne][colonne] == 0 && !surLeSnake(ligne,colonne))	{
		grille[ligne][colonne] = GetRandomValue(1,9);
		n --;
		}
	}
}

static void	nouvellePartie()
{
libererSnake();
memset(grille,0,sizeof(grille));
ajouterEnTete(NBLIG / 2,4);
ajouterEnTete(NBLIG / 2,5);
ajouterEnTete(NBLIG / 2,6);
dirLigne = 0;
dirColonne = 1;
nbTouches = grandir = score = nbMangees = 0;
nouveauRecord = couleurDuSnake = 0;
genererDuManger(NB_MANGER_AU_DEPART);
}

/* prend la premiere touche utile : on ne peut pas aller en arriere */
static void	tourner()
{
int	i,touche,fait;

fait = 0;
while(nbTouches > 0 && !fait)	{
	touche = touches[0];
	nbTouches --;
	for(i = 0;i < nbTouches;i ++)
		touches[i] = touches[i + 1];
	if(dirLigne == 0 && (touche == KEY_UP || touche == KEY_DOWN))	{
		dirLigne = (touche == KEY_UP) ? -1 : 1;
		dirColonne = 0;
		fait = 1;
		}
	else if(dirColonne == 0 && (touche == KEY_LEFT || touche == KEY_RIGHT))	{
		dirColonne = (touche == KEY_LEFT) ? -1 : 1;
		dirLigne = 0;
		fait = 1;
		}
	}
}

/* avance d'une case ; rend 0 si c'est perdu */
static int	avancer()
{
int	ligne,colonne,valeur;

tourner();
ligne = tete->ligne + dirLigne;
colonne = tete->colonne + dirColonne;
if(triche)	{
	ligne = (ligne + NBLIG) % NBLIG;
	colonne = (colonne + NBCOL) % NBCOL;
	}
else if(ligne < 0 || ligne >= NBLIG || colonne < 0 || colonne >= NBCOL)
	return(0);

/* la case de la queue est permise si elle se libere en meme temps */
if(!triche && surLeSnake(ligne,colonne)
	&& (grandir > 0 || ligne != queue->ligne || colonne != queue->colonne))
	return(0);
if(grandir > 0)
	grandir --;
else
	supprimerQueue();
ajouterEnTete(ligne,colonne);

valeur = grille[ligne][colonne];
if(valeur > 0)	{
	grille[ligne][colonne] = 0;
	score += valeur;
	grandir += valeur;
	nbMangees ++;
	couleurDuSnake = valeur;
	genererDuManger(1);
	SetSoundPitch(sonManger,0.8 + valeur * 0.1);
	PlaySound(sonManger);
	}
return(1);
}

static void	partiePerdue()
{
PlaySound(sonPerdu);
if(score > meilleurScore && !triche)	{
	meilleurScore = score;
	meilleurAmanger = nbMangees;
	nouveauRecord = 1;
	ecrireScoreDansFichier();
	}
}

/* -------------------------------- les sons ------------------------------- */

/* fabrique un son qui glisse d'une note a l'autre, sans aucun fichier */
static Sound	fabriquerSon(note1,note2,duree)
double note1,note2,duree;
{
Wave	onde;
Sound	son;
short	*t;
int	i,n;
double	phase,reste;

n = duree * FREQ;
t = (short *) MemAlloc(n * sizeof(short));
phase = 0;
for(i = 0;i < n;i ++)	{
	reste = 1.0 - (double) i / n;
	phase += 2 * PI * (note2 + (note1 - note2) * reste) / FREQ;
	t[i] = 9000 * reste * sin(phase);
	}
onde.frameCount = n;
onde.sampleRate = FREQ;
onde.sampleSize = 16;
onde.channels = 1;
onde.data = t;
son = LoadSoundFromWave(onde);
UnloadWave(onde);
return(son);
}

/* ------------------------------- l'affichage ----------------------------- */

static void	centrer(texte,y,taille,couleur)
char *texte;
int y,taille;
Color couleur;
{
DrawText(texte,(LARGEUR - MeasureText(texte,taille)) / 2,y,taille,couleur);
}

static void	dessinerFruit(ligne,colonne)
int ligne,colonne;
{
int	x,y,valeur;
char	chiffre[2];

valeur = grille[ligne][colonne];
x = MARGE + colonne * CASE + CASE / 2;
y = HAUT + ligne * CASE + CASE / 2;
DrawCircle(x,y,CASE / 2 - 1,couleurs[valeur]);
chiffre[0] = '0' + valeur;
chiffre[1] = '\0';
DrawText(chiffre,x - MeasureText(chiffre,10) / 2,y - 5,10,WHITE);
}

static void	dessinerSnake()
{
struct S_uneCellule	*cellule;
Color	couleur;
int	x,y;

couleur = couleurs[couleurDuSnake];
for(cellule = queue;cellule != NULL;cellule = cellule->suiv)	{
	x = MARGE + cellule->colonne * CASE;
	y = HAUT + cellule->ligne * CASE;
	DrawRectangle(x + 1,y + 1,CASE - 2,CASE - 2,couleur);
	}
/* les yeux, du cote ou il va */
x = MARGE + tete->colonne * CASE + CASE / 2 + dirColonne * 4;
y = HAUT + tete->ligne * CASE + CASE / 2 + dirLigne * 4;
DrawCircle(x + dirLigne * 4,y + dirColonne * 4,3,WHITE);
DrawCircle(x - dirLigne * 4,y - dirColonne * 4,3,WHITE);
DrawCircle(x + dirLigne * 4 + dirColonne,y + dirColonne * 4 + dirLigne,1.5,BLACK);
DrawCircle(x - dirLigne * 4 + dirColonne,y - dirColonne * 4 + dirLigne,1.5,BLACK);
}

static void	dessiner(etat)
int etat;
{
int	i,j;
char	ligne[80];

BeginDrawing();
ClearBackground(RAYWHITE);

snprintf(ligne,sizeof(ligne),"Score : %d",score);
DrawText(ligne,MARGE,15,20,couleurs[couleurDuSnake]);
snprintf(ligne,sizeof(ligne),"Fruits : %d",nbMangees);
DrawText(ligne,230,15,20,DARKGRAY);
snprintf(ligne,sizeof(ligne),"Record : %d",meilleurScore);
DrawText(ligne,430,15,20,DARKGRAY);
if(triche)
	DrawText("TRICHE",LARGEUR - MARGE - MeasureText("TRICHE",20),15,20,MAROON);

for(i = 0;i < NBLIG;i ++)
	for(j = 0;j < NBCOL;j ++)
		if(grille[i][j] > 0)
			dessinerFruit(i,j);
dessinerSnake();
DrawRectangleLines(MARGE - 1,HAUT - 1,NBCOL * CASE + 2,NBLIG * CASE + 2,
	triche ? LIGHTGRAY : DARKGRAY);

if(etat != JEU)	{
	DrawRectangle(MARGE,HAUT,NBCOL * CASE,NBLIG * CASE,Fade(RAYWHITE,0.8));
	if(etat == ATTENTE)	{
		centrer("SNAKE",HAUT + 170,60,DARKGREEN);
		centrer(VERSION,HAUT + 235,20,GRAY);
		centrer("Une flèche pour partir   ESPACE : pause   ECHAP : quitter",
			HAUT + 285,20,DARKGRAY);
		}
	else if(etat == PAUSE)	{
		centrer("PAUSE",HAUT + 180,60,DARKGRAY);
		centrer("ESPACE : reprendre",HAUT + 270,20,DARKGRAY);
		}
	else	{
		centrer("GAME OVER",HAUT + 170,60,MAROON);
		if(nouveauRecord)
			centrer("Nouveau record !",HAUT + 240,20,DARKGREEN);
		centrer("ENTREE : rejouer   ECHAP : quitter",HAUT + 285,20,DARKGRAY);
		}
	}
EndDrawing();
}

/* ---------------------------------- le jeu ------------------------------- */

int	main(argc,argv)
int argc;
char *argv[];
{
int	etat,touche,delai;
double	prochain;		/* heure du prochain pas */

triche = (argc > 1 && !strcmp(argv[1],PASSE_MURAILLE));
SetConfigFlags(FLAG_WINDOW_HIGHDPI);	/* toute la fenetre sur un ecran Retina */
InitWindow(LARGEUR,HAUTEUR,"Snake");
InitAudioDevice();
SetTargetFPS(60);
sonManger = fabriquerSon(600.0,900.0,0.08);
sonPerdu = fabriquerSon(400.0,80.0,0.6);
lectureScoreDansFichier();
nouvellePartie();
etat = ATTENTE;
prochain = 0;

while(!WindowShouldClose())	{
	while((touche = GetKeyPressed()) != 0)	{
		if(touche == KEY_SPACE && etat == JEU)
			etat = PAUSE;
		else if(touche == KEY_SPACE && etat == PAUSE)
			etat = JEU;
		else if((touche == KEY_ENTER || touche == KEY_KP_ENTER) && etat == PERDU)	{
			nouvellePartie();
			etat = ATTENTE;
			}
		else if(touche == KEY_UP || touche == KEY_DOWN
			|| touche == KEY_LEFT || touche == KEY_RIGHT)	{
			if(etat == ATTENTE)
				etat = JEU;
			if(etat == JEU && nbTouches < MAXTOUCHES)
				touches[nbTouches ++] = touche;
			}
		}
	if(etat == JEU && GetTime() >= prochain)	{
		if(!avancer())	{
			partiePerdue();
			etat = PERDU;
			}
		delai = DELAI_DEPART - nbMangees;
		if(delai < DELAI_MIN)
			delai = DELAI_MIN;
		prochain = GetTime() + delai / 1000.0;
		}
	dessiner(etat);
	}

libererSnake();
UnloadSound(sonManger);
UnloadSound(sonPerdu);
CloseAudioDevice();
CloseWindow();
return(0);
}
