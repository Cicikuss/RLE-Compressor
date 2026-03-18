#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//Version 1: Simple RLE compressor and decompressor using [count][value] format for compressed data.
/*
 * RLE (Run-Length Encoding) Compressor/Decompressor
    * This program implements a simple RLE compressor and decompressor. 
    * It reads an input file, compresses or decompresses it based on the user's choice, and writes the output to a new file. The compressed file is named "compressed.rle" and the decompressed file is named "decompressed.txt". 
    * The program handles basic error checking for file operations and provides usage instructions if the user does not provide the correct arguments.
 */


// Function prototypes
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


// Function to compress the input file using RLE
//[count][value] format for compressed data 
void compress(const char *input_file, const char *output_file){
    FILE *file = fopen(input_file , "rb");
    FILE *output = fopen(output_file, "wb");
    if(!file){
        printf("Error opening file: %s\n", input_file);
        exit(EXIT_FAILURE);
    }
     if(!output){
        printf("Error opening file: %s\n", output_file);
        exit(EXIT_FAILURE);
    }
    int prev_char = getc(file);
    int current_char;
    int count = 1;
    while ((current_char = getc(file)) != EOF)
    {
        
        if(current_char == prev_char){
            count++;
            if(count >= 255){
                fputc(count, output);
                fputc(prev_char, output);
                count = 0;
            }
        }
        else{
            fputc(count, output);
            fputc(prev_char, output);
            prev_char = current_char;
            count = 1;
        }
    }

    fputc(count, output);
    fputc(prev_char, output);
    printf("Compression completed. Output file: %s\n", output_file);
   

    fclose(file);
    fclose(output);


}


// Function to decompress the input file using RLE
void decompress(const char *input_file, const char *output_file){
    FILE *file = fopen(input_file , "rb");
    FILE *output = fopen(output_file, "wb");
    if(!file){
        printf("Error opening file: %s\n", input_file);
        exit(EXIT_FAILURE);
    }
    if(!output){
        printf("Error opening file: %s\n", output_file);
        exit(EXIT_FAILURE);
    }
    int count;
    int value;
   while ((count = getc(file)) != EOF && (value = getc(file)) != EOF)
    {
        for(int i = 0; i < count; i++){
            fputc(value, output);
        }
    }
    printf("Decompression completed. Output file: %s\n", output_file);
    fclose(file);
    fclose(output);

}