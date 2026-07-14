#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <fcntl.h>
#include <sys/sendfile.h>
#include <unistd.h>

void main()
{
	// Server socket file descriptor.
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	const struct sockaddr_in addr = {
		.sin_family = AF_INET,
		.sin_port = htons(8080), // 0x901f
		.sin_addr = 0
	};

	// To give sockfd its address, contains port number and IP address.
	bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));

	// Make sockfd the server that accepts incoming connection requests.
	listen(sockfd, 10);

	// creates a file descriptor of the connected socket.
	int clientfd = accept(sockfd, 0, 0);

	char buffer[256] = {0}; 
	recv(clientfd, buffer, 256, 0);

	// GET /file.html ...
	char *file = buffer + 5;
	*strchr(file, ' ') = 0;

	int openedfd = open(file, O_RDONLY);
	sendfile(clientfd, openedfd, 0, 256);

	close(openedfd);
	close(clientfd);
	close(sockfd);
}
