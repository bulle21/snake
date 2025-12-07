import pygame
import sys

# Initialiser Pygame
pygame.init()

# Dimensions de la fenêtre
screen_width = 800
screen_height = 600
screen = pygame.display.set_mode((screen_width, screen_height))
pygame.display.set_caption("Exemple Pygame")

# Couleurs
RED = (255, 0, 0)
WHITE = (255, 255, 255)

# Position initiale du carré
x = 100
y = 100
speed = 5

# Boucle principale du jeu
running = True
while running:
    # Gérer les événements
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Gérer les touches du clavier
    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        x -= speed
    if keys[pygame.K_RIGHT]:
        x += speed
    if keys[pygame.K_UP]:
        y -= speed
    if keys[pygame.K_DOWN]:
        y += speed
    if keys[pygame.K_ESCAPE]:
        running = False

    # Remplir l'écran en blanc
    screen.fill(WHITE)

    # Dessiner le carré rouge
    pygame.draw.rect(screen, RED, (x, y, 50, 50))

    # Mettre à jour l'écran
    pygame.display.flip()

    # Limiter le nombre d'images par seconde
    pygame.time.Clock().tick(60)

# Quitter Pygame
pygame.quit()
sys.exit()

