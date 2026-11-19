# MultiThreading
On génère chaque chunk dans la render distance avec un thread. Chaque chunk créer son buffer vulkan avec ses vertices et indices à l'intérieur.
Puis chaque frame on donne la commande à Vulkan de dessiner les chunks qui dans la render distamce (puis le frustum mais tkt)

# Frustum culling
On rend que ce qui se trouve dans le champ de la camera. On utilise le AABB ici puisque les bordures sont directement les bordures du chunks.

Le frustum se rapproche de la perspective.

# Greedy meshing 
https://gedge.ca/blog/2014-08-17-greedy-voxel-meshing/


# Ajout d'ImGui
Singleton un peu dégeu mais accessible partout à travers toutes les classes donc on a tous les attributs (fps, coordonnées, etc...)
