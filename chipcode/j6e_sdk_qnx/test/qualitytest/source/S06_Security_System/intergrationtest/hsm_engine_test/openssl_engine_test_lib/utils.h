#ifndef UNILS_H
#define UNILS_H

#ifdef __cplusplus
extern "C" {
#endif

#define	DEBUG 1


#ifdef LOG_TAG
#undef LOG_TAG
#endif

#define LOG_TAG			"[ENGINE_TEST]"

extern char* curve_string[];

#ifdef Log_Debug
#undef Log_Debug
#endif

#ifdef Log_Error
#undef Log_Error
#endif

#ifdef DEBUG
void print_buffer(const char *desc, const unsigned char *buffer, size_t len);
//#define PRINT_BUFFER  	PRINT_BUFFER(d, b, l)
#define PRINT_BUFFER(d, b, l) 		\
		do{ 						\
			print_buffer(d, b, l);	\
			usleep(30000);			\
		}while (0);

/* #define Log_Debug(...) 	pr_debug(__VA_ARGS__); */
#define Log_Debug(...) 	printf(__VA_ARGS__);
#else
#define Log_Debug
#endif
	
/* #define Log_Error(...) 	pr_err(__VA_ARGS__); */
#define Log_Error(...) 	printf(__VA_ARGS__);

#define ENTER			Log_Debug("------------------------------%s %d enter------------------\n", __func__, __LINE__);
#define LEAVE			Log_Debug("------------------------------%s %d leave------------------\n", __func__, __LINE__);

typedef struct {
   	const uint8_t* secret_key;
   	const uint8_t* public_key;
	uint32_t ph_flag;
	const uint8_t* context;
	int context_len;
   	const uint8_t* message;
	int message_len;
 	const uint8_t* signature;
} rfc_8032_7_1_t;

#define RFC_8032_7_1_ARRAY_SIZE 10 // Replace with actual size
extern rfc_8032_7_1_t rfc_8032_7_1[RFC_8032_7_1_ARRAY_SIZE];

uint32_t get_random_number(uint32_t min_number, uint32_t max_number);
int32_t get_random(void *buf, size_t len);

#ifdef __cplusplus
}
#endif/* End of the 'extern "C"' block */

#endif /* UNILS_H */
