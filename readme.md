# 🚀 Projet : Connectivité C++ avec MariaDB/MySQL

## 📝 Description du Projet

Ce dépôt contient un exemple de code C++ (`test.cpp`) qui sert de démonstration complète pour la gestion des bases de données relationnelles sur un système **Linux Mint** (ou tout autre système basé sur Debian/Ubuntu).

Le programme utilise l'**API C native de MariaDB/MySQL** (`libmariadb-dev`) pour établir une connexion à la base de données `biblio` et effectuer les quatre opérations fondamentales **CRUD** (Create, Read, Update, Delete) sur une table nommée `livres`.

-----

## 🛠️ Prérequis et Configuration

Pour que ce projet fonctionne, les éléments suivants doivent être en place :

### 1\. Environnement Linux Mint

Assurez-vous d'avoir le compilateur C++ et la librairie de développement MariaDB :

```bash
# Met à jour les paquets et installe les outils de compilation essentiels
sudo apt update
sudo apt install build-essential libmariadb-dev
```

### 2\. Configuration de la Base de Données

Les paramètres de connexion sont codés en dur dans le fichier `test.cpp`. **Vous devez vérifier ou créer** l'utilisateur et la base de données suivants sur votre serveur MariaDB/MySQL :

| Paramètre | Valeur dans `test.cpp` | Rôle |
| :--- | :--- | :--- |
| **Hôte** | `localhost` | Adresse du serveur de base de données. |
| **Utilisateur** | `username` | Nom d'utilisateur ayant les droits. |
| **Mot de passe** | `*******` | Mot de passe de l'utilisateur. |
| **Base de données** | `biblio` | Nom de la base de données cible. |

#### Création de la Base et de la Table

Connectez-vous à votre SGBD (par exemple, avec l'utilisateur `root`) et exécutez le script SQL suivant :

```sql
-- Crée la base de données
CREATE DATABASE IF NOT EXISTS biblio;
USE biblio;

-- Crée la table 'livres' pour les opérations CRUD
CREATE TABLE IF NOT EXISTS livres (
    id INT AUTO_INCREMENT PRIMARY KEY,
    titre VARCHAR(255) NOT NULL,
    auteur VARCHAR(255) NOT NULL
);
```

-----

## 🚀 Compilation et Exécution

### 1\. Compilation

Utilisez la commande `mariadb_config` pour obtenir automatiquement les drapeaux `-I` (inclusion) et `-L` (librairie) nécessaires. C'est la méthode la plus robuste sur Linux :

```bash
g++ db_crud.cpp -o db_app $(mariadb_config --cflags --libs)
```

### 2\. Exécution

Lancez l'application compilée :

```bash
./db_app
```

### Comportement du Programme

Le programme va :

1.  Afficher le statut de la connexion.
2.  Exécuter un **CREATE** (Insertion d'un livre).
3.  Exécuter un **READ** (Affichage des livres insérés).
4.  Exécuter un **UPDATE** (Modification du titre du livre).
5.  Exécuter un **READ** (Affichage après la mise à jour).
6.  Exécuter un **DELETE** (Suppression du livre).

-----