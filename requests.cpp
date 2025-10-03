#include <stdlib.h>     /* exit, atoi, malloc, free */
#include <stdio.h>
#include <unistd.h>     /* read, write, close */
#include <string.h>     /* memcpy, memset */
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>
#include "helpers.h"
#include "requests.h"

char *compute_get_request(char *host, char *url, char *query_params,
    char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the method name, URL, request params (if any) and protocol type
    if (query_params != NULL) {
        sprintf(line, "GET %s?%s HTTP/1.1", url, query_params);
    } else {
        sprintf(line, "GET %s HTTP/1.1", url);
    }

    compute_message(message, line);

    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);
    // Step 3 (optional): add headers and/or cookies, according to the protocol format
    if (cookies != NULL) {
        char buff[7000] = "";;
        sprintf(line, "Cookie: ");
        strcat(buff, line);;
        //compute_message(message, line);
        for(int i = 0; i < cookies_count; i++) {
            sprintf(line, "%s;", cookies[i]);
            strcat(buff, line);
            //compute_message(message, line);
        }
        compute_message(message, buff);
    }

    if (token != NULL) {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    // Step 4: add final new line
    compute_message(message, "");
    return message;
}


char *compute_post_request(char *host, char *url, char* content_type, char **body_data,
    int body_data_fields_count, char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);
    
    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);
    /* Step 3: add necessary headers (Content-Type and Content-Length are mandatory)
            in order to write Content-Length you must first compute the message size
    */
    
    int szz = 0;
    for(int i = 0; i < body_data_fields_count; i++)
        szz += strlen(body_data[i]);
    szz += body_data_fields_count - 1;

    char aux[5000] = "";
    
    for(int i = 0; i < body_data_fields_count; i++){
        strcat(aux,  body_data[i]);
        if(i != body_data_fields_count - 1)
            strcat(aux,  "&");
    }
    strcat(body_data_buffer, aux);    
    sprintf(line, "Content-type: %s",  content_type);
    compute_message(message, line);

    sprintf(line, "Content-length: %d", szz);
    compute_message(message, line);

    if (token != NULL) {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }
    // Step 4 (optional): add cookies
    if (cookies != NULL) {
        char buff[7000] = "";;
        sprintf(line, "Cookie: ");
        strcat(buff, line);;
        //compute_message(message, line);
        for(int i = 0; i < cookies_count; i++) {
            sprintf(line, "%s;", cookies[i]);
            strcat(buff, line);
            //compute_message(message, line);
        }
        compute_message(message, buff);
    }
    // Step 5: a        dd new line at end of header
    compute_message(message, "");
    // Step 6: add the actual payload data
    memset(line, 0, LINELEN);
    strcat(message, body_data_buffer);

    free(line);
    return message;
}

char *compute_delete_request(char *host, char *url, char *query_params,
    char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the method name, URL, request params (if any) and protocol type
    if (query_params != NULL) {
        sprintf(line, "DELETE %s?%s HTTP/1.1", url, query_params);
    } else {
        sprintf(line, "DELETE %s HTTP/1.1", url);
    }

    compute_message(message, line);

    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);
    // Step 3 (optional): add headers and/or cookies, according to the protocol format
    if (cookies != NULL) {
        char buff[7000] = "";;
        sprintf(line, "Cookie: ");
        strcat(buff, line);;
        //compute_message(message, line);
        for(int i = 0; i < cookies_count; i++) {
            sprintf(line, "%s;", cookies[i]);
            strcat(buff, line);
            //compute_message(message, line);
        }
        compute_message(message, buff);
    }

    if (token != NULL) {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    // Step 4: add final new line
    compute_message(message, "");
    return message;
}

char *compute_put_request(char *host, char *url, char* content_type, char **body_data,
    int body_data_fields_count, char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "PUT %s HTTP/1.1", url);
    compute_message(message, line);
    
    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);
    /* Step 3: add necessary headers (Content-Type and Content-Length are mandatory)
            in order to write Content-Length you must first compute the message size
    */
    
    int szz = 0;
    for(int i = 0; i < body_data_fields_count; i++)
        szz += strlen(body_data[i]);
    szz += body_data_fields_count - 1;

    char aux[5000] = "";
    
    for(int i = 0; i < body_data_fields_count; i++){
        strcat(aux,  body_data[i]);
        if(i != body_data_fields_count - 1)
            strcat(aux,  "&");
    }
    strcat(body_data_buffer, aux);    
    sprintf(line, "Content-type: %s",  content_type);
    compute_message(message, line);

    sprintf(line, "Content-length: %d", szz);
    compute_message(message, line);

    if (token != NULL) {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }
    // Step 4 (optional): add cookies
    if (cookies != NULL) {
        char buff[7000] = "";;
        sprintf(line, "Cookie: ");
        strcat(buff, line);;
        //compute_message(message, line);
        for(int i = 0; i < cookies_count; i++) {
            sprintf(line, "%s;", cookies[i]);
            strcat(buff, line);
            //compute_message(message, line);
        }
        compute_message(message, buff);
    }
    // Step 5: a        dd new line at end of header
    compute_message(message, "");
    // Step 6: add the actual payload data
    memset(line, 0, LINELEN);
    strcat(message, body_data_buffer);

    free(line);
    return message;
}
