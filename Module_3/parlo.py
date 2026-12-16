# Circuit Playground Express - Tableau de communication sonore
# CircuitPython
#
# Chaque pad joue un fichier audio :
#   A1 = boire     A2 = dormir     A3 = toilette
#   A5 = manger    A6 = maison     A7 = tablette

import time
import board
import digitalio
import touchio
import audiocore

try:
    from audioio import AudioOut
except ImportError:
    from audiopwmio import PWMAudioOut as AudioOut

# ---------- Reglages : pad -> fichier audio ----------
BOUTONS = [
    (board.A1, "boire.wav"),
    (board.A2, "dormir.wav"),
    (board.A3, "toilette.wav"),
    (board.A5, "manger.wav"),
    (board.A6, "maison.wav"),
    (board.A7, "tablette.wav"),
]
# -----------------------------------------------------

# Activer l'amplificateur du haut-parleur integre
ampli = digitalio.DigitalInOut(board.SPEAKER_ENABLE)
ampli.switch_to_output(value=True)

audio = AudioOut(board.SPEAKER)


def jouer_wav(nom):
    try:
        with open(nom, "rb") as f:
            wav = audiocore.WaveFile(f)
            audio.play(wav)
            while audio.playing:
                pass
    except OSError:
        print("Fichier introuvable :", nom)


# Preparer chaque pad tactile
pads = [(touchio.TouchIn(broche), fichier) for broche, fichier in BOUTONS]

print("Pret !")

while True:
    for pad, fichier in pads:
        if pad.value:
            print("Touche :", fichier)
            jouer_wav(fichier)

            # Attendre qu'on relache le pad pour ne pas rejouer en boucle
            while pad.value:
                time.sleep(0.05)
            break  # un seul son a la fois

    time.sleep(0.03)