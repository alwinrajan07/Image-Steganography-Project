
#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"

#include<stdlib.h>
#include<string.h>

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *ptr = strchr(argv[2], '.'); //check first character is . or not
    if(ptr != NULL && strcmp(ptr, ".bmp") == 0) // if it is bmp 
    {
        decInfo -> src_image_fname = argv[2];  //copy it 
    }
    else
    {
        printf("give correct extension for source image file \n");
        return e_failure;
    }
    if(argv[3] == NULL) //if third argument is not opened
    {
        printf("INFO: No output name given, using default: decoded_output\n");
        decInfo->dest_fname = malloc(50);   // Allocate writable space ✅
        if (decInfo->dest_fname == NULL) // if it is not opened 
        {
            printf("ERROR: Memory allocation failed\n");
            return e_failure;
        }
        strcpy(decInfo->dest_fname, "decoded_output"); // copy the name into destination file
    }
    else
    {
        // Allocate memory and safely copy argv[3] before trimming
        decInfo->dest_fname = malloc(strlen(argv[3]) + 1);
        if (decInfo->dest_fname == NULL)
        {
            printf("ERROR: Memory allocation failed\n");
            return e_failure;
        }

        strcpy(decInfo->dest_fname, argv[3]);
        char *pt = strchr(decInfo->dest_fname, '.');
        if (pt != NULL)
        {
            *pt = '\0'; // Safe to modify this copy
        }
        
    }

    return e_success;
}

/* Function Definitions */

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_image_files(decInfo) == e_success) // call open file
    {
        if(skip_bmp_header(decInfo -> fptr_src_image, decInfo -> fptr_src_image) == e_success) //call skip header
        {
            if(decode_magic_string(MAGIC_STRING, decInfo) == e_success) // call decode magic string
            {
                if(decode_file_extn_size(&decInfo -> size_extn_secret_file, decInfo) == e_success) // call decode file extn size
                {
                    if(decode_secret_file_extn(decInfo -> extn_secret_file, decInfo) == e_success) // call decode secret file extn
                    {
                        if(decode_secret_file_size(&decInfo -> size_secret_file, decInfo) == e_success) // call decode secret file size
                        {
                            if(decode_secret_file_data(decInfo) == e_success) // call decode secret file data
                            {
                                fclose(decInfo -> fptr_src_image); // fclose src image 
                                printf(" Decoding completed successfully !!!\n");
                                return e_success;
                            }
                            else
                            {
                                //printf("ERROR: Decoding secret file data failed\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("ERROR: Decoding secret file size failed\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("ERROR: Decoding secret file extension failed\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("ERROR: Decoding file extension size failed\n");
                    return e_failure;
                }
            }
            else
            {
                printf("ERROR: Decoding magic string failed\n");
                return e_failure;   
            }
        }
        else
        {
            printf("ERROR: Skipping BMP header failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }

}

Status open_image_files(DecodeInfo *decInfo)
{
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);

    	return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image, 54, SEEK_SET);//skip header file
    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        char buffer[8];
        fread(buffer, sizeof(buffer), 1, decInfo -> fptr_src_image); //read 8 byte from output bmp

        char data = 0;
        decode_byte_from_lsb(&data,buffer);// pass data to store byte
        if(data != MAGIC_STRING[i]) // compare it to magic string
        {
            printf("ERROR: Magic string not matched\n");
            return e_failure;
        }
    }
    return e_success;
}

Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;
    for(int i = 0; i < 8; i++)
    {
        *data |= (image_buffer[i] & 1) << (7-i); // to store data
    }
    return e_success;
}

Status decode_file_extn_size(int *extn_size, DecodeInfo *decInfo)
{
    char image_buffer[32];
    // Read 32 bytes from stego image to decode extn size
    if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1) //check if read was correct or not read 32 byte
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    // Decode extn size from image buffer
    if(decode_int_from_lsb(extn_size, image_buffer) == e_success)  
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Decoding extn size failed\n");
        return e_failure;
    }
}
Status decode_int_from_lsb(int *data, char *image_buffer)
{
    *data = 0;
    for(int i = 0; i < 32; i++)
    {
        *data |= (image_buffer[i] & 1) << (31-i);
    }
    return e_success;
}

Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo)
{
    for(int i = 0; i < decInfo -> size_extn_secret_file; i++)
    {
        char image_buffer[8];
        // Read 8 bytes from stego image to decode one byte
        if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
        {
            printf("ERROR: fread failed\n");
            return e_failure;
        }

        char data = 0;
        // Decode one byte from image buffer
        if(decode_byte_from_lsb(&data, image_buffer) == e_success)
        {
            file_extn[i] = data;
        }
        else
        {
            printf("ERROR: Decoding secret file extension failed\n");
            return e_failure;
        }
    }
    file_extn[decInfo -> size_extn_secret_file] = '\0';

    // Prepare destination file name
    
    strcat(decInfo->dest_fname, file_extn);

    return e_success;
}

Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo)
{
    char image_buffer[32];
    // Read 64 bytes from stego image to decode file size
    if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    // Decode file size from image buffer
    if(decode_int_from_lsb(file_size, image_buffer) == e_success)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Decoding secret file size failed\n");
        return e_failure;
    }
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo -> fptr_dest = fopen(decInfo -> dest_fname, "w");
    if(decInfo -> fptr_dest == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo -> dest_fname);

        return e_failure;
    }

    free(decInfo->dest_fname);
    for(int i = 0; i < decInfo -> size_secret_file; i++)
    {
        char image_buffer[8];
        // Read 8 bytes from stego image to decode one byte
        if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
        {
            printf("ERROR: fread failed\n");
            return e_failure;
        }

        char data = 0;
        //Decode one byte from image buffer
        if(decode_byte_from_lsb(&data, image_buffer) == e_success)
        {
            // Write the decoded byte to destination file
            //printf("Enter");
            fwrite(&data, sizeof(data), 1, decInfo -> fptr_dest);
        }
        else
        {
            printf("ERROR: Decoding secret file data failed\n");
            return e_failure;
        }
    }
    fclose(decInfo -> fptr_dest);
    return e_success;
}