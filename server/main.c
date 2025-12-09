#include <assert.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

int main() 
{
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  assert(sockfd != -1);

	struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(8080)};
  char ipv4[] = "127.0.0.1";
  int rc = inet_pton(AF_INET, ipv4, &addr.sin_addr);
  assert(rc > 0 && "Error: Invalid IP address or host");

	rc = bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));
  if(rc != 0){
    printf("errno %d\n", errno);
  }
  assert(rc == 0);

	rc = listen(sockfd, 10);
  assert(rc == 0);

	int clientfd = accept(sockfd, NULL, NULL);
  assert(clientfd  != -1);

	SSL_CTX* ctx = SSL_CTX_new(TLS_server_method());
  assert(ctx != NULL);

	SSL* ssl = SSL_new(ctx);
  assert(ssl != NULL);

	rc = SSL_set_fd(ssl, clientfd);
  assert(rc == 1 && "Error setting the file descriptor");

  rc = SSL_use_certificate_file(ssl, "cert.pem", SSL_FILETYPE_PEM);
  assert(rc == 1 && "Error reading certificate");

	rc = SSL_use_PrivateKey_file(ssl, "key.pem", SSL_FILETYPE_PEM);
  assert(rc == 1 && "Error reading private key");
  
	rc = SSL_accept(ssl);
  assert(rc == 1 && "Error while accepting connection");

	char buffer[1024] = {0};
	rc = SSL_read(ssl, buffer, 1023);
  assert(rc > 0 && "Error while reading the buffer");
	// GET /file ....
  char needle[] = "GET /"; 
  char* it = strstr(buffer, needle);
  assert(it != NULL && "Only GET supported");

	char* file_request = it + strlen(needle); 
	char metadata[] = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n";

	char response[1024] = {0};
	memcpy(response, metadata, strlen(metadata));

	if (strncmp(file_request, "index.html ", 10) == 0) {
		FILE* f = fopen("index.html", "r");
		rc = fread(response + strlen(metadata), 1024 - strlen(metadata) - 1, 1, f);
    (void)rc;
		fclose(f);
	} else {
		char error[] = "No page found";
		memcpy(response + strlen(metadata), error, strlen(error));
	}

	rc = SSL_write(ssl, response, 1024);
  assert(rc > 1);

	SSL_shutdown(ssl);

	SSL_free(ssl);
	SSL_CTX_free(ctx);

  return EXIT_SUCCESS;
}
