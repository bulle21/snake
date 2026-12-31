# snake sous terminal en langage C
en langage C sous osx ou linux debian, Ubuntu ou raspbian
utilise ncurses (sudo apt-get install libncurses5-dev libncursesw5-dev --> linux et bew install ncurses sous osx)

compilation :
make 

lancement : 
./snake
ou ./snake triche

en cours 
decembre 2024


rajout des couleurs et des fruits (entre 1 et 9 points avec la taille qui augmente en fonction)
et d'un fichier des records.

## Version avec raylib

Dans le dossier `raylib`, le même jeu dans une fenêtre, avec des couleurs et des sons.
Il faut [raylib](https://www.raylib.com) :

```sh
cd raylib
make
./snake-raylib
```

ou `./snake-raylib triche` pour traverser les murs.

![Le snake avec raylib](raylib/capture.png)
