#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define THRESHOLD 2

/*Version 2: Hybrid RLE compressor and decompressor using a more compact format for compressed data,
 allowing for both literal runs and repeated runs.
*/

//Function prototypes
void compress(const char *input_file, const char *output_file);
void decompress(const char *input_file, const char *output_file);

int main(int argc, char *argv[]) {
    
    if(argc != 4){
        printf("Usage: %s [compress|decompress] <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    if(!strcmp(argv[1],"compress")){
        printf("Compressing...\n");
        compress(argv[2], argv[3]);
    }
    else if(!strcmp(argv[1],"decompress")){
        printf("Decompressing...\n");
        decompress(argv[2], argv[3]);
    }
    else{
        printf("Invalid option: %s\n", argv[1]);
        printf("Usage: %s [compress|decompress] <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    return 0;
}

void compress(const char *input_file, const char *output_file){
    FILE *file = fopen(input_file , "rb");
   
    if(!file){
        printf("Error opening file: %s\n", input_file);
        exit(EXIT_FAILURE);
    }
    FILE *output = fopen(output_file, "wb");
    if(!output){
        printf("Error opening file: %s\n", output_file);
        fclose(file);
        exit(EXIT_FAILURE);
    }
   int prev_char = getc(file);
   if(prev_char == EOF){
    fclose(file);
    fclose(output);
    return;
   }
   int current_char;
   unsigned char literal_buf[128];
   int literal_len = 0;
   while (prev_char != EOF){
    current_char = getc(file);
    int run_len=1;
    while(run_len < 128 && current_char == prev_char && current_char != EOF){
        
        run_len++;
        current_char = getc(file);
    }
    if(run_len > THRESHOLD){
        if(literal_len > 0){
        fputc(literal_len-1, output);
        fwrite(literal_buf, 1, literal_len, output);
        literal_len = 0;
        }
       fputc((unsigned char)(1 - run_len), output);
       fputc((unsigned char)prev_char, output);
    }else {
        for(int i=0; i<run_len; i++){
            literal_buf[literal_len++] = (unsigned char)prev_char;
            if(literal_len == 128){
                fputc(127, output);
                fwrite(literal_buf, 1, literal_len, output);
                literal_len = 0;
            }
        }
    }
    prev_char = current_char; 

   }
   if(literal_len > 0){
        fputc(literal_len-1, output);
        fwrite(literal_buf, 1, literal_len, output);
   }

    fclose(file);
    fclose(output);
}


void decompress(const char *input_file, const char *output_file){
    FILE *file = fopen(input_file , "rb");
    if(!file){
        printf("Error opening file: %s\n", input_file);
        exit(EXIT_FAILURE);
    }
    FILE *output = fopen(output_file, "wb");
    if(!output){
        printf("Error opening file: %s\n", output_file);
        fclose(file);
        exit(EXIT_FAILURE);
    }

    int head;
    int value;
    while((head = getc(file)) != EOF){
        signed char s_head = (signed char)head;
        if(s_head >=0){
            for(int i=0; i<s_head+1; i++){
                value = getc(file);
                if(value == EOF){
                    break;
                }
                fputc(value, output);
            }
        }
        else{
            value = getc(file);
            if(value == EOF){
                break;
            }
            for(int i=0; i<1 - s_head; i++){
                fputc(value, output);
            }
        }
    }
   
    fclose(file);
    fclose(output);
}