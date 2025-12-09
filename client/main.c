#include <assert.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <string.h>
#include <stdio.h>

int main() 
{
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  assert(sockfd != -1 && "Error while opening socket");

  struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(8080)};
  int rc = inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
  assert(rc > 0 && "Error: Invalid IP address or host");

  rc = connect(sockfd,(struct sockaddr*)&addr, sizeof(addr));
  assert(rc == 0 && "No server found at IP address");

  SSL_CTX* ctx = SSL_CTX_new(TLS_method());
  assert(ctx != NULL);

  SSL* ssl = SSL_new(ctx);
  assert(ssl != NULL);

  rc = SSL_set_fd(ssl, sockfd);
  assert(rc == 1);

  rc = SSL_connect(ssl);
  assert(rc == 1);

  char request[] = "GET /index.html\r\n\r\n";
  rc = SSL_write(ssl, request, strlen(request));
  assert(rc > 0); 

  char buffer[1024] = {0};
  rc = SSL_read(ssl, buffer, 1023);
  assert(rc > 0);

  printf("Response:\n%s\n", buffer);

  SSL_free(ssl);
  SSL_CTX_free(ctx);

  return EXIT_SUCCESS;
}

