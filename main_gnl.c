#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

// int	main(int argc, char **argv)
// {
// 	int		fd;
// 	char	*line;

// 	if (argc < 2)
// 	{
// 		fd = 0; // stdin
// 	}
// 	else
// 	{
// 		fd = open(argv[1], O_RDONLY);
// 		if (fd < 0)
// 		{
// 			perror("open");
// 			return (1);
// 		}
// 	}
// 	while ((line = get_next_line(fd)) != NULL)
// 	{
// 		printf("LINE: %s", line);
// 		free(line);
// 	}
// 	if (argc >= 2)
// 		close(fd);
// 	return (0);
// }

#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*result;
	int		i;

	i = 0;
	fd = open("text.txt", O_RDONLY);
	while ((result = get_next_line(fd)))
	{
		if (result == NULL)
			break ;
		i++;
		printf("%d: %s", i, result);
		free(result);
	}
	close(fd);
	return (0);
}

// #include <stdio.h>
// #include <stdlib.h>

// // --- FUNCTION 1: Using an Auto (Non-Static) Variable ---
// // This variable is created and destroyed on the stack with every call.
// void auto_counter(void)
// {
//     // 'counter' is automatically initialized to 0 every time the function starts.
//     int counter = 0; 
    
//     counter++;
//     printf("Auto Counter (Reset): %d\n", counter);
// }

// // --- FUNCTION 2: Using a Static Variable ---
// // This variable is created once in the data segment and retains its value.
// void static_counter(void)
// {
//     // 'persistent_counter' is initialized to 0 ONLY on the first call.
//     // On subsequent calls, it keeps the value it had when the function last exited.
//     static int persistent_counter = 0; 
    
//     persistent_counter++;
//     printf("Static Counter (Persistent): %d\n", persistent_counter);
// }

// // --- MAIN TEST FUNCTION ---
// int main(void)
// {
//     printf("--- Testing Auto (Non-Static) Counter ---\n");
//     printf("Result should always be 1.\n");
//     auto_counter();
//     auto_counter();
//     auto_counter();

//     printf("\n--- Testing Static Counter (Like GNL's Buffer) ---\n");
//     printf("Result should increase sequentially.\n");
//     static_counter();
//     static_counter();
//     static_counter();

//     return (0);
// }