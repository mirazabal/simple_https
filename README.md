# To generate a certificate
openssl req -x509 -newkey rsa:4096 -keyout key.pem -out cert.pem -sha256 -days 365 -nodes
# To test https using curl (since the certificate is self signed..)
curl https://127.0.0.1:8080/index.html --insecure
