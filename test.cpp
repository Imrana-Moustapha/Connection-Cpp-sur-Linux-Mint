#include <iostream>
#include <mariadb/mysql.h> // L'en-tête principal pour l'API C

using namespace std;

int main() {
    // 1. Initialiser la structure MySQL (Connexion)
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL) {
        cerr << "Erreur: mysql_init() a échoué." << endl;
        return 1;
    }

    // Paramètres de connexion
    const char *host = "localhost";
    const char *user = "Imrana"; // À remplacer par votre utilisateur
    const char *passwd = "90022294"; // À remplacer par votre mot de passe
    const char *db = "biblio"; // À remplacer par votre nom de base de données
    unsigned int port = 3306;





    // 2. Établir la connexion
    // On utilise 0 pour le socket et 0 pour les flags clients par défaut
    if (mysql_real_connect(conn, host, user, passwd, db, port, 0, 0) == NULL) {
        cerr << "Erreur de connexion : " << mysql_error(conn) << endl;
        mysql_close(conn);
        return 1;
    }

    cout << "Connexion MariaDB/MySQL réussie." << endl;

    // 3. Exécuter une requête (Query)
    const char *query = "SELECT 'Connexion OK' AS statut, NOW() AS heure_serveur";
    if (mysql_query(conn, query)) {
        cerr << "Erreur de requête : " << mysql_error(conn) << endl;
        mysql_close(conn);
        return 1;
    }

    // 4. Récupérer le jeu de résultats
    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL) {
        cerr << "Erreur: mysql_store_result() a échoué. " << mysql_error(conn) << endl;
        mysql_close(conn);
        return 1;
    }

    // 5. Lire les résultats (une seule ligne/deux colonnes dans cet exemple)
    MYSQL_ROW row;
    
    // Afficher les noms des colonnes
    MYSQL_FIELD *fields;
    fields = mysql_fetch_fields(res);
    cout << "---------------------------------" << endl;
    for (unsigned int i = 0; i < mysql_num_fields(res); i++) {
        cout << fields[i].name << "\t| ";
    }
    cout << endl << "---------------------------------" << endl;
    
    // Afficher les données
    while ((row = mysql_fetch_row(res))) {
        for (unsigned int i = 0; i < mysql_num_fields(res); i++) {
            cout << row[i] << "\t| ";
        }
        cout << endl;
    }
    cout << "---------------------------------" << endl;

    // Exemple CRUD

    // CREATE: Insérer un livre
    const char *insert_query = "INSERT INTO livres (titre, auteur) VALUES ('Le Petit Prince', 'Antoine de Saint-Exupéry')";
    if (mysql_query(conn, insert_query)) {
        cerr << "Erreur lors de l'insertion : " << mysql_error(conn) << endl;
    } else {
        cout << "Livre inséré avec succès." << endl;
    }

    // READ: Sélectionner tous les livres
    const char *select_query = "SELECT id, titre, auteur FROM livres";
    if (mysql_query(conn, select_query)) {
        cerr << "Erreur lors de la sélection : " << mysql_error(conn) << endl;
    } else {
        MYSQL_RES *select_res = mysql_store_result(conn);
        if (select_res) {
            MYSQL_ROW select_row;
            cout << "Liste des livres:" << endl;
            while ((select_row = mysql_fetch_row(select_res))) {
                cout << "ID: " << select_row[0] << ", Titre: " << select_row[1] << ", Auteur: " << select_row[2] << endl;
            }
            mysql_free_result(select_res);
        }
    }

    // UPDATE: Modifier le titre d'un livre
    const char *update_query = "UPDATE livres SET titre = 'Le Petit Prince (édition révisée)' WHERE titre = 'Le Petit Prince'";
    if (mysql_query(conn, update_query)) {
        cerr << "Erreur lors de la mise à jour : " << mysql_error(conn) << endl;
    } else {
        cout << "Livre mis à jour avec succès." << endl;
    }

    // DELETE: Supprimer un livre
    const char *delete_query = "DELETE FROM livres WHERE titre = 'Le Petit Prince (édition révisée)'";
    if (mysql_query(conn, delete_query)) {
        cerr << "Erreur lors de la suppression : " << mysql_error(conn) << endl;
    } else {
        cout << "Livre supprimé avec succès." << endl;
    }

    // 6. Nettoyage
    mysql_free_result(res);
    mysql_close(conn);

    return 0;
}
