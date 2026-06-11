#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"



OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0) //if second argument is -e 
     {
        return e_encode; //return e_encode
     }
     else if(strcmp(argv[1],"-d")==0) // return second argument is -d
     {
        return e_decode; // return e_decode
     }
     else
     {
        return e_unsupported;
     }
 }  

int main(int argc,char *argv[])
{
   if(argc < 3)
   {
      printf("Error : Give sufficient argument pass\n");
      printf("----------------------------------------\n");
      printf("-------------FOR ENCODING----------------\n");
      printf("./a.out -e <source_image_file> <secret_file> <output_image(optional)>\n");
      printf("----------------------------------------\n");

      printf("\n");
      printf("----------------------------------------\n");
      printf("-------------FOR DECODING----------------\n");
      printf("./a.out -d <output_image_file>  <output_file(optional)>\n");
      printf("----------------------------------------\n");

      return 0;

   }
    
   
     int ret=check_operation_type(argv);
     if(ret==0) //if return is encode 
     {
      if((argc == 4) || (argc == 5)) //it must have 4 or more parameters
      {
         EncodeInfo encInfo;
         if(read_and_validate_encode_args(argv,&encInfo)==e_success) //validate
         {
            do_encoding(&encInfo);// call encoding
         }
         else
         {
            printf("Error : Read and validate fail\n");
         }
      }
      else
      {
         printf("Error : give sufficient arguments\n");
      }
     }
     else if(ret==1) //return decode
     {
        if((argc == 3) || (argc == 4))
        {
         DecodeInfo decInfo;
         if (read_and_validate_decode_args(argv,&decInfo)==e_success) //call decode validation
         {
            do_decoding(&decInfo); //call decode function
         }
         else
         {
            printf("Error : Read and validate fail\n");
         }
        }
        else
        {
          printf("Error : give sufficient arguments\n");
        }
     }
     else
     {
         printf("Error : give sufficient arguments\n");
     }

    return 0;
}
