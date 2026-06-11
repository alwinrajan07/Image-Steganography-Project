#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include<string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image) // it is used to get image size
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);//first 18 bytes is used to store main information about header

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);//next 4byte is used to store width
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);//next 4byte is used to store height
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3; //3 byte per pixel
}

uint get_file_size(FILE *fptr) //to get the file size
{
    unsigned  int c; 
    fseek(fptr,0,SEEK_END); //get the size 
    c = ftell(fptr);
    rewind(fptr);
    return c;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r"); //store the source image content by using pointers
    // Do Error handling
    if (encInfo->fptr_src_image == NULL) //if the source file was not openend print error
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r"); // want to open the content of secret by using file pointer
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname); //if not open print error

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w"); //want to open the content of destination file by using file pointer
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)//if not openend print error
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(argv[2][0]!='.')// check first character is . or not
    {
        if(strstr(argv[2],".bmp")!=NULL) //check second argument have .bmp extension or not
        {
            encInfo->src_image_fname=argv[2];//store second argument into src_image_fname
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    if(argv[3][0]!='.')//check first character is . or not
    {
        if((strstr(argv[3],".txt")!=NULL)||(strstr(argv[3],".c")!=NULL)||(strstr(argv[3],".sh")!=NULL)||(strstr(argv[3],".h")!=NULL))//check third argument have .bmp,.txt,.sh,.c extension or not
        {
            encInfo->secret_fname=argv[3];//store the 3rd agrument in secret_fname
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    if(argv[4]==NULL) //check fourth character is NULL
    {
        encInfo->stego_image_fname="default.bmp"; //store int stego image
        
    }

    else
    {
        if(argv[4][0]!='.') //check first character is . or not
        {
            if(strstr(argv[4],".bmp")!=NULL) //check .bmp or not
            {
                encInfo->stego_image_fname=argv[4]; // add forth argument to 4th file  
            }
            else
            {
                return e_failure;
            }
        }
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
   if(open_files(encInfo)==e_success) // call the open files 
   {

    if(check_capacity(encInfo)==e_success) // call the check capacity
    {

        if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success) // copy bmp header
        {

            if(encode_magic_string(MAGIC_STRING, encInfo) == e_success) // call encode magic string
            {

                if(encode_secret_file_extn_size(encInfo->extn_secret_file,encInfo) == e_success) // call encode secret file extention size
                {

                    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_success) // call the secret file ext
                    {

                        if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success) // call secret_file_size
                        {

                            if(encode_secret_file_data(encInfo) == e_success) //call secret file data
                             {

                                if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success) // call copy remaining
                                {
                                    printf("Encode done succesfully !!!\n");
                                    fclose(encInfo->fptr_src_image);
                                    fclose(encInfo->fptr_secret);
                                    fclose(encInfo->fptr_stego_image);
                                }

                                else
                                {
                                    return e_failure;
                                }
                            }

                            else
                            {
                                return e_failure;
                            }
                                
                        }

                        else
                        {
                            return e_failure;
                        }
                    }

                    else
                    {
                        return e_failure;
                    }
                }

                else
                {
                    return e_failure;
                }
            }

            else
            {
                return e_failure;
            }
        }

        else
        {
            return e_failure;
        }
    }

    else
    {
        return e_failure;
    }
   }

   else
   {
    return e_failure;
   }
}

Status check_capacity(EncodeInfo *encInfo)
{
    int check_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); //check image size of bmp
    int exlen;
    char* ptr;
    ptr = strchr(encInfo->secret_fname,'.');
    strcpy(encInfo->extn_secret_file,ptr);
    exlen = strlen(encInfo->extn_secret_file);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);//copy the file data size
    int size=((strlen(MAGIC_STRING) + sizeof(int)+ exlen + encInfo->size_secret_file +sizeof(int))*8)+54;//add header plus things want to encode
    if(check_capacity > size) //check image capacity of bmp is greater than calculate thing
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char size[54];
    rewind(fptr_src_image);
    fread(size,1,54,fptr_src_image); // by changing offset
    fwrite(size,1,54,fptr_dest_image); //copy bmp header 
    if(ftell(fptr_src_image) ==  ftell(fptr_dest_image)) //check it is equal or not
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char arr[8];
    for(uint i = 0; i < strlen(magic_string) ; i++)  //loop runs at 2 types
    {
        fread(arr,1,8,encInfo->fptr_src_image);  //read 8 byte from source file
        encode_byte_to_lsb(magic_string[i],arr); //pass 8 byte for encoding
        fwrite(arr,1,8,encInfo->fptr_stego_image); //write 8 byte in destination file
    }
    if(ftell(encInfo->fptr_src_image) ==  ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
        char bit_data;
        for(int i = 7 ;i >= 0; i--) //loop runs for 7 times
        {
            // bit_data=((data>>i)&1); //get last bit of 1 bit from character
            // image_buffer[7-i]=image_buffer[7-i]&(~1); //clear it 
            // image_buffer[7-i]=bit_data|image_buffer[7-i];// and add it respect get bit
            image_buffer[7 - i] = (image_buffer[7 - i] & (~1)) | ((data >> i) & 1);
        }
        return e_success;
}

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,1,32,encInfo->fptr_src_image);    //take 32 byte from source file
    encode_byte_to_int(strlen(file_extn),arr);  //pass extention and 32 byte
    fwrite(arr,1,32,encInfo->fptr_stego_image); //write encode 
    if(ftell(encInfo->fptr_src_image) ==  ftell(encInfo->fptr_stego_image)) //get compare to check error
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}


Status encode_byte_to_int(int data, char *image_buffer)
{
    int bit_data = 0;
    for(int i = 31;i >=0 ; i--)
    {
       // bit_data=((data>>i)&1);
        //image_buffer[31-i]=image_buffer[31-i]&(~1);
        //image_buffer[31-i]=bit_data|image_buffer[31-i];
        image_buffer[31 - i] = (image_buffer[31 - i] & (~1)) | ((data >> i) & 1);
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[8];  //just create a buffer
    for(uint i = 0; i <strlen(file_extn); i++)
    {
        fread(arr,1,8,encInfo->fptr_src_image); //read 8 byte from source image
        encode_byte_to_lsb(file_extn[i],arr); //pass 1 byte of extention
        fwrite(arr,1,8,encInfo->fptr_stego_image); //write 8 byte in to destination file
    }
    if(ftell(encInfo->fptr_src_image) ==  ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr,1,32,encInfo->fptr_src_image); //read 32 byte from source image
    encode_byte_to_int(file_size,arr); // pass the file size for decode
    fwrite(arr,1,32,encInfo->fptr_stego_image); //write 32 byte in to destination file
    if(ftell(encInfo->fptr_src_image) ==  ftell(encInfo->fptr_stego_image))
    {
        //printf("\ne_filesize = %d\n", file_size);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char arr[8];
    //printf("\ndata size %ld\n", encInfo -> size_secret_file);
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret); // store size in structure variable size secret file
    rewind(encInfo->fptr_secret);


    for(int i=0;i<encInfo->size_secret_file;i++) // upto size loop need to run
    {
        fread(arr,1,8,encInfo->fptr_src_image); // read 8 byte from sorce image
        char str;
        fread(&str, sizeof(char),1,encInfo->fptr_secret); //read one character from secret data 
        encode_byte_to_lsb(str,arr);
        fwrite(arr,1,8,encInfo->fptr_stego_image); // write in to destination file
    }
    if(ftell(encInfo->fptr_src_image) ==  ftell(encInfo->fptr_stego_image))
    {
        // printf("encoding %ld bytes from %s\n",encInfo->size_secret_file,encInfo->secret_fname);
        return e_success;
    }
    else
    {
        return e_failure;
    }
   // printf("encoding %ld bytes from %s\n",encInfo->size_secret_file,encInfo->secret_fname);
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while((ch=getc(fptr_src))!=EOF) // copy remaining data
    {
        fputc(ch,fptr_dest);
    }
    if(ftell(fptr_src) ==  ftell(fptr_dest))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

