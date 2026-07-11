# EasyMosaic

Ceci est  projet personnel dans lequel je documente mes recherches et reflexions.

Ce dossier découvre comment nous pourrion répondre à la problématique suivante : 

Quand une caméra est posée sur une monture équatoriale, nous pourrions aimer le fait de pouvoir mettre la caméra sur un petit moteur, afin de pouvoir faire pivoter le boitier sur un axe entre chaques pauses. En particulier, cet outil sera particulièrement intéréssant avec des focales moyennes (70-400mm). L'idée d'avoir un moteur dédié trouve son intérêt dans le fait que cela peut permettre de faire des pauses longues classiques en ciel profond sur l'objet avec une autre caméra en parallèle. C'est une manière de pouvoir tirer plus de clichés des belles nuits.
Cela aidera aussi à réaliser des mosaiques de gros objets avec de grosses focales.


Comment automatiser la prise de mosaïques en astrophotographie ?

Ce projet va d'abord s'occuper du côté informatique du problème, pour ensuite penser une application de ces programmes IRL en créant le support adéquat.

## Programmation

### Algorithmique (C)
- Il faut dans un premier temps prévoir l'algorithmique du problème : déterminer le champs selon la cam et l'optique, la distance angulaire à parcourir entre chaque pauses, la possibilité de faire plus de pauses au centre (sur l'objet), prévoir le pourcentage d'image se superposant entre deux images consécutives
- Proposer la possibilité de décider de la répartition des images

### Conception (C/Cpp)
- Faire une API pour le moteur à utiliser dans un .c

## Conception

- Profiter de l'impression 3D et de la découpe laser
- Utiliser un moteur a courant continu assez précis ou un moteur pas à pas
- Utiliser une queue d'aronde pré-existante
- Utiliser une esp32 si possible pour controler le moteur
- On va utiliser deux engrenages l'uns contre l'autre ce qui aura pour effet d'inverser le sens de rotation effectif. Pour éviter les confusions dans le programme, on va volontairement inverser les deux cables du moteur pour inverser la direction de rotation.

## Sources
Control DC motors using esp32 : 
https://esp32io.com/tutorials/esp32-dc-motor

Etablish connection with your computer :
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/establish-serial-connection.html
