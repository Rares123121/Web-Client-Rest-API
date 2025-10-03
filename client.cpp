#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <iomanip>
#include "helpers.h"
#include "requests.h"
#include "json.hpp"

using namespace std;
using jsonText = nlohmann::json;

char *host = (char *)"63.32.125.183";
int port = 8081;

string admin_cookie = "";
unordered_map<string, string> user; // nume si cookie
string nume = "";
string token= "";

void loginAdmin() {
    string username, password;
    cout << "username = ";
    getline(cin, username);
    cout << "password = ";
    getline(cin, password);

    jsonText txt;
    txt["username"] = username;
    txt["password"] = password;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    char *message = compute_post_request(host, (char *)"/api/v1/tema/admin/login", 
                    (char *)"application/json", body, 1, NULL, 0, NULL);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Admin autentificat cu succes" << endl;
        char *s = strstr(response, "session=");
        // scot cookie admin
        char *end = strstr(s, ";");
        int lungime = end - s;
        admin_cookie = string(s, lungime);
    } else {
        cout << "Eroare" << endl;
    }

    free(message);
    free(response);
}

void addUser() {
    if (admin_cookie.empty()) {
        cout << "Eroare" << endl;
        return;
    }

    string username, password;
    cout << "username=";
    getline(cin, username);
    cout << "password=";
    getline(cin, password);

    jsonText txt;
    txt["username"] = username;
    txt["password"] = password;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    char *cookies[] = {(char *)admin_cookie.c_str()};

    char *message = compute_post_request(host, (char *)"/api/v1/tema/admin/users", 
                    (char *)"application/json", body, 1, cookies, 1, NULL);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);
    
    if (strstr(response, "CREATED") != NULL) {
        cout << "SUCCESS: Utilizator adăugat cu succes" << endl;
    } else {
        cout << "Eroare" << endl;
    }

    free(message);
    free(response);
}

void getUsers() {
    if (admin_cookie.empty()) {
        cout << "Eroare admin" << endl;
        return;
    }

    char *cookies[] = {(char *)admin_cookie.c_str()};

    char *message = compute_get_request(host, (char *)"/api/v1/tema/admin/users",
                    NULL, cookies, 1, NULL);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);
    
    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Lista utilizatorilor" << endl;
        char *p = response;
        int count = 1;
        int ok = 1;
        while ((p = strstr(p, "\"password\":\"")) != NULL && ok == 1) {
            // afisez o lista cu useri si parolele lor
            p += strlen("\"password\":\"");
            char *pass_end = strchr(p, '"');
            if (!pass_end)
                ok = 0;
            *pass_end = '\0';
            string password = p;

            char *username_pos = strstr(pass_end + 1, "\"username\":\"");
            if (!username_pos)
                ok = 0;
            username_pos += strlen("\"username\":\"");
            char *username_end = strchr(username_pos, '"');
            if (!username_end)
                ok = 0;
            *username_end = '\0';
            string username = username_pos;

            cout << "#" << count++ << " " << username << ":" << password << endl;

            p = username_end + 1;
        }
    } else {
        cout << "Eroare" << endl;

    }

    free(message);
    free(response);
}

void deleteUser() {
    if (admin_cookie.empty()) {
        cout << "Nu esti admin" << endl;
        return;
    }

    string username;
    cout << "username=";
    getline(cin, username);

    string url = "/api/v1/tema/admin/users/" + username;

    char *cookies[] = {(char *)admin_cookie.c_str()};

    char *message = compute_delete_request(host, (char *)url.c_str(), NULL, cookies, 1, NULL);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);
    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Utilizator șters" << endl;
    } else {
        cout << "Eroare" << endl;
    }

    free(message);
    free(response);
}

void logoutAdmin() {
    if (admin_cookie.empty()) {
        cout << "Eroare: Nu esti logat ca admin" << endl;
        return;
    }

    char *cookies[] = {(char *)admin_cookie.c_str()};

    char *message = compute_get_request(host, (char *)"/api/v1/tema/admin/logout", NULL, cookies, 1, NULL);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Admin delogat" << endl;
        admin_cookie = "";
    } else {
        cout << "Eroaree" << endl;
    }
    free(message);
    free(response);
}

void loginNormal(){
    string admin_username, username, password;
    cout << "admin_username=";
    getline(cin, admin_username);
    cout << "username=";
    getline(cin, username);
    cout << "password=";
    getline(cin, password);
    
    nume = username;

    jsonText txt;
    txt["admin_username"] = admin_username;
    txt["username"] = username;
    txt["password"] = password;

    string rez = txt.dump();

    char *body[] = {(char *)rez.c_str()};
    char *mes = compute_post_request(host, (char *)"/api/v1/tema/user/login", 
                (char *)"application/json", body, 1, NULL, 0, NULL);
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, mes);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCESS: Autentificare reușită" << endl;
        string cookieUserNomarl = "";
        // scot cookie user 
        char *start = strstr(response, "session=");
        char *end = strchr(start, ';');
        cookieUserNomarl = string(start, end - start);
        user[username] = cookieUserNomarl;
    } else {
        cout << "Autentificare esuata" << endl;
    }
    free(mes);
    free(response);
}

void getAcces() {
    if(user.find(nume) == user.end()){
        cout << "Nu esti autentificat" << endl;
        return;
    }

    char *cookie[] = {(char *)user[nume].c_str()};
    char *msg = compute_get_request(host, (char *)"/api/v1/tema/library/access", NULL, cookie, 1, NULL);
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msg);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);
    
    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Token JWT primit" << endl;
        // scot tokenul JWT
        char *start = strstr(response, "\"token\":\"");
        start += strlen("\"token\":\"");
        char *end = strchr(start, '"');
        string rez = string(start, end - start);
        token = rez;
    } else {
        cout << "Token nu a fost primit" << endl;
    }

    free(msg);
    free(response);
}

void getMovies(){
    if(token.empty()){
        cout << "Nu ai acces" << endl;
        return;
    }

    char *cookie[] = {(char *)user[nume].c_str()};
    char *msg = compute_get_request(host, (char *)"/api/v1/tema/library/movies", 
                NULL, cookie, 1, (char *)token.c_str());
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msg);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if (strstr(response, "OK") != NULL) {
        cout << "SUCCESS: Lista filmelor" << endl;
        char *start = response;
        // scot id + titlu
        while((start = strstr(start, "\"id\":")) != NULL) {
            start += strlen("\"id\":");
            int idScos = atoi(start);
            char *titlu = strstr(start, "\"title\":\"");
            titlu += strlen("\"title\":\"");
            char *end = strchr(titlu, '"');
            string titluRez = string(titlu, end - titlu);
            cout << '#' << idScos << " " << titluRez << endl;
            start = end + 1;
        }
    } else {
        cout << "Eroare" << endl;
    }

    free(msg);
    free(response);
}

void add_movie() {
    if(token.empty()){
        cout << "Nu exista" << endl;
        return;
    }

    string title, description, aux;
    int year;
    double rating;

    cout << "title=";
    getline(cin, title);
    cout << "year=";
    cin >> year;
    getline(cin, aux);
    cout << "description=";
    getline(cin, description);
    cout << "rating=";
    cin >> rating;
    getline(cin, aux);

    jsonText txt;
    txt["title"] = title;
    txt["year"] = year;
    txt["description"] = description;
    txt["rating"] = rating;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    char *msg = compute_post_request(host, (char *)"/api/v1/tema/library/movies", (char *)"application/json",
                body, 1, NULL, 0, (char *)token.c_str());

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msg);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);
    
    if(strstr(response, "CREATED")){
        cout << "SUCCES: Film adaugat" << endl;
    } else {
        cout << "EROARE" << endl;
    }
    free(msg);
    free(response);
}

void get_movie() {
    if(token.empty()){
        cout << "Nu esti autenitifcat" << endl;
        return;
    }

    int id;
    string aux;
    cout << "id=";
    cin >> id;
    getline(cin, aux);

    char *cookie[] = {(char *)user[nume].c_str()};
    string path = "/api/v1/tema/library/movies/" + to_string(id);
    char *meesaj = compute_get_request(host, (char *)path.c_str(), NULL, cookie, 1, (char *)token.c_str());
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, meesaj);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(response != NULL) {
        char *start = strstr(response, "{");
        if(start != NULL){
            // afisez sub fromat JSON
            jsonText txt = jsonText::parse(start);
            txt.erase("id");
            txt.erase("user_id");
            cout << setw(2) << txt << endl;
        }
        else cout << "Eroare" << endl;
    } else cout << "eroare" << endl;
    free(meesaj);
    free(response);
}

void update_movie() {

    if(token.empty()){
        cout << "Nu esti logat" << endl;
        return;
    }

    int id, year;
    string desc, titlu, aux;
    double rating;

    cout << "id=";
    cin >> id;
    getline(cin, aux);
    cout << "title=";
    getline(cin, titlu);
    cout << "year=";
    cin >> year;
    getline(cin, aux);
    cout << "description=";
    getline(cin, desc);
    cout << "rating=";
    cin >> rating;
    getline(cin, aux);
    // construiesc un body 
    // folosind biblioteca de JSON
    jsonText txt;
    txt["title"] = titlu;
    txt["year"] = year;
    txt["description"] = desc;
    txt["rating"] = rating;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    string path = "/api/v1/tema/library/movies/" + to_string(id);
    char *cookie[] = {(char *)user[nume].c_str()};
    char *mesaj = compute_put_request(host, (char *)path.c_str(), (char *)"application/json",
                    body, 1, cookie, 1, (char *)token.c_str());
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, mesaj);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCES: Film actualizat" << endl;
    } else {
        cout << "Eroare" << endl;
    }
    free(mesaj);
    free(response);
}

void delete_movie() {
    if(token.empty()){
        cout << "Nu ai token" << endl;
        return;
    }

    int id;
    string aux;
    cout << "id=";
    cin >> id;
    getline(cin, aux);

    string path = "/api/v1/tema/library/movies/" + to_string(id);
    char *cookie[] = {(char *)user[nume].c_str()};
    char *mesaj = compute_delete_request(host, (char *)path.c_str(), NULL, cookie, 1, (char *)token.c_str());
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, mesaj);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCESS: Film șters cu succes" << endl;
    } else {
        cout << "Eroare" << endl;
    }
    free(mesaj);
    free(response);
}

void getCollectii() {
    if(token.empty()) {
        cout << "Nu aoi token" << endl;
        return;
    }

    char *cokkie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    char *mes = compute_get_request(host, (char *)"/api/v1/tema/library/collections", 
                    NULL, cokkie, 1, tok);
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, mes);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCESS: Lista colecțiilor" << endl;
        char *start = response;
        while((start = strstr(start, "\"id\":")) != NULL){
            // trec prin id uri si titluri 
            // si le extrag
            start += strlen("\"id\":");
            int id = atoi(start);
            char *titlu = strstr(start, "\"title\":\"");
            titlu += strlen("\"title\":\"");
            char *end = strchr(titlu, '"');
            string titluRez = string(titlu, end - titlu);
            cout << '#' << id << ": " << titluRez << endl;
            start = end + 1;
        }
    } else {
        cout << "Eroare" << endl;
    }

    free(mes);
    free(response);
}

void getCollection(){
    if(token.empty()) {
        cout << "Nu aoi token" << endl;
        return;
    }

    int id;
    string aux;
    cout << "id=";
    cin >> id;
    getline(cin, aux); //scot newline

    string path = "/api/v1/tema/library/collections/" + to_string(id);
    char *cokkie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    char *msj = compute_get_request(host, (char *)path.c_str(), NULL, cokkie, 1, tok);
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msj);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCESS: Detalii colecție" << endl;
        string titlu, owner;
        char *start = response; // incep prin a extrage numele ownerului
        start = strstr(start, "\"owner\":");
        start += strlen("\"owner\":\"");
        char *end = strchr(start, '"');
        owner = string(start, end - start);
        start = end + 1; // trec la titlu
        start = strstr(start, "\"title\":");
        start += strlen("\"title\":\"");
        char *end2 = strchr(start, '"');
        titlu = string(start, end2 - start);
        cout << "title: " << titlu << endl;
        cout << "owner: " << owner << endl;
        char *ids = strstr(response, "\"movies\":[");
        ids += strlen("\"movies\":[");
        while(1){
            //iterez prin campurile movies si scot id si titlu
            ids = strstr(ids, "\"id\":");
            if(!ids)
                break;
            
            ids += strlen("\"id\":");
            int idd = atoi(ids);
            ids = strstr(ids, "\"title\":");
            if(!ids)
                break;
            ids += strlen("\"title\":\"");
            char *end3 = strchr(ids, '"');
            string titluFilm = string(ids, end3 - ids);
            cout << "#" << idd << ": " << titluFilm << endl;
            ids = end3 + 1;
        }
    } else {
        cout << "Eroare" << endl;
    }

    free(msj);
    free(response);
}

void addColl() {
    if(token.empty()) {
        cout << "Nu aoi token" << endl;
        return;
    }

    string titlu, aux;
    int nr;
    vector<int> iduri;
    cout << "title=";
    getline(cin, titlu);
    cout << "num_movies=";
    cin >> nr;
    getline(cin, aux);
    for(int i = 0; i < nr; i++){
        int id;
        cout << "movie_id[" << i << "]=";
        cin >> id;
        getline(cin, aux);
        iduri.push_back(id);
    }

    jsonText txt;
    txt["title"] = titlu;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    char *cookie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    char *msg = compute_post_request(host, (char *)"/api/v1/tema/library/collections", (char *)"application/json", 
                    body, 1, cookie, 1, tok);

    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msg);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "error") != NULL){
        cout << "eroare" << endl;
        free(msg);
        free(response);
        fflush(stdout);
        return;
    }

    int id_colection;
    char *start = response;
    start = strstr(start, "\"id\":");
    start += strlen("\"id\":");
    id_colection = atoi(start);
    free(msg);
    free(response);
    string path2 = "/api/v1/tema/library/collections/" + to_string(id_colection) + "/movies";
    int ok = 1;
    for(int i = 0; i < nr; i++){
        int id_curr = iduri[i];
        jsonText txt;
        txt["id"] = id_curr;
        string rez2 = txt.dump();
        char *new_body[] = {(char *)rez2.c_str()};
        
        char *msg2 = compute_post_request(host, (char *)path2.c_str(), (char *)"application/json", new_body, 1, cookie, 1, tok);
        int sockfd2 = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
        send_to_server(sockfd2, msg2);
        char *response2 = receive_from_server(sockfd2);
        close_connection(sockfd2);
        if(strstr(response2, "error") != NULL){
            ok = 0;
        }

        free(msg2);
        free(response2);
    }
    if(ok == 1)
        cout << "SUCCESS: Colecție adăugată" << endl;
    else cout << "Eroare" << endl;
    fflush(stdout);
}

void delCollection(){
    if(token.empty()){
        cout << "Nu ai token" << endl;
        return;
    }

    int id;
    string aux;
    cout << "id=";
    cin >> id;
    getline(cin, aux);
    string path = "/api/v1/tema/library/collections/" + to_string(id);
    char *cokkie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    char *msg = compute_delete_request(host, (char *)path.c_str(), NULL, cokkie, 1, tok);
    int sockfd2 = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd2, msg);
    char *response2 = receive_from_server(sockfd2);
    close_connection(sockfd2);

    if(strstr(response2, "OK") != NULL) {
        cout << "SUCCESS: Colecție ștearsă" << endl;
    } else {
        cout << "Eroare raspuns" << endl;
    }
    free(msg);
    free(response2);

}

void add_movie_to_col(){
    if(token.empty()){
        cout << "Nu ai token" << endl;
        return;
    }

    int idFilm, idCol;
    string aux;
    cout << "collection_id=";
    cin >> idCol;
    getline(cin, aux);
    cout << "movie_id=";
    cin >> idFilm;
    getline(cin, aux);

    char *cokkie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    string path2 = "/api/v1/tema/library/collections/" + to_string(idCol) + "/movies";
    jsonText txt;
    txt["id"] = idFilm;
    string rez = txt.dump();
    char *body[] = {(char *)rez.c_str()};
    char *mes = compute_post_request(host, (char *)path2.c_str(), (char *)"application/json", body, 1, cokkie, 1, tok);
    int sockfd2 = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd2, mes);
    char *response2 = receive_from_server(sockfd2);
    close_connection(sockfd2);

    if(strstr(response2, "CREATED") != NULL){
        cout << "SUCCESS: Film adăugat în colecție" << endl;
    } else {
        cout << "eroare raspuns" << endl;
    }
    free(mes);
    free(response2);
}

void delFromCol(){
    if(token.empty()){
        cout << "Nu ai token" << endl;
        return;
    }

    int idFilm, idCol;
    string aux;
    cout << "collection_id=";
    cin >> idCol;
    getline(cin, aux);
    cout << "movie_id=";
    cin >> idFilm;
    getline(cin, aux);

    char *cokkie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    string path2 = "/api/v1/tema/library/collections/" + to_string(idCol) + "/movies/" + to_string(idFilm);
    char *mes2 = compute_delete_request(host, (char *)path2.c_str(), NULL, cokkie, 1, tok);
    int sockfd2 = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd2, mes2);
    char *response2 = receive_from_server(sockfd2);
    close_connection(sockfd2);

    if(strstr(response2, "OK") != NULL){
        cout << "SUCCESS: Film șters din colecție" << endl;
    } else {
        cout << "eroare raspuns" << endl;
    }
    
    free(response2);
    free(mes2);
}

void logout_normal(){
    if(token.empty()){
        cout << "Nu ai token" << endl;
        return;
    }

    char *cookie[] = {(char *)user[nume].c_str()};
    char *tok = (char *)token.c_str();
    char *msg = compute_get_request(host, (char *)"/api/v1/tema/user/logout", NULL, cookie, 1, tok);
    int sockfd = open_connection(host, port, AF_INET, SOCK_STREAM, 0);
    send_to_server(sockfd, msg);
    char *response = receive_from_server(sockfd);
    close_connection(sockfd);

    if(strstr(response, "OK") != NULL){
        cout << "SUCCESS: Utilizator delogat" << endl;
        token = "";
        nume = "";
        user.clear();
    } else {
        cout << "eroare" << endl;
    }

    free(msg);
    free(response);
}

int main() {
    string command;
    setvbuf(stdout, NULL, _IONBF, 0);
    while (getline(cin, command)) {
        if (command == "login_admin") {
            loginAdmin();
        } else if(command == "add_user") {
            addUser();
        } else if (command == "get_users") {
            getUsers();
        } else if (command == "delete_user") {
            deleteUser();
        } else if (command == "logout_admin") {
            logoutAdmin();
        } else if(command == "login"){
            loginNormal();
        } else if(command == "get_access"){
            getAcces();
        } else if(command == "get_movies"){
            getMovies();
        } else if(command == "add_movie"){
            add_movie();
        } else if(command == "get_movie"){
            get_movie();
        } else if(command == "update_movie"){
            update_movie();
        } else if(command == "delete_movie"){
            delete_movie();
        } else if(command == "exit"){
            exit(1);
        } else if(command == "get_collections"){
            getCollectii();
        } else if(command == "get_collection"){
            getCollection();
        } else if(command == "add_collection"){
            addColl();
        } else if(command == "delete_collection"){
            delCollection();
        } else if(command == "add_movie_to_collection"){
            add_movie_to_col();
        } else if(command == "delete_movie_from_collection") {
            delFromCol();
        } else if(command == "logout"){
            logout_normal();
        }
    }

    return 0;
}
