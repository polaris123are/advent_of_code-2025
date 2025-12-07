//
// Created by Dell on 05/12/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


char* fgets_comma(char* buffer,FILE * fd,int n_size,int size_of_bytes){


    size_t n=0;
    size_t readed=0;
    //go to the last element and add \0

    char buffer_func[size_of_bytes+1];


    while((n=fread(buffer_func+readed,1,size_of_bytes,fd))!=-1){
        //when we see if this if there is a , here  or not
        //we can use index

        readed=readed+n;

        buffer_func[readed]='\0';//this is last item


        char *p = strchr(buffer_func, ',');


        if(p==NULL){
            continue;
            //we need to read more
        }

        *p='\0';



        //if exist we want to do somthing like this
        //we need to return we will
        //if we want to return char we need to create it at the global
        //did i need to create a new var
        strcpy(buffer,buffer_func);
        memmove(buffer_func,p, strlen(p));

        return buffer;

    }








    //if there is a delimiter i need to do somthing


    //if there is no delimiter i need to do somthing else


}





bool validate_if_correct(char* number){

    int number_of_element_to_compare=1;

    int i=1;

    size_t length_char=strlen(number);


    while(true){

        /*printf("new loop\n\n");

        char buffer[10];
        char other_buffer[10];
        memcpy(buffer,number,number_of_element_to_compare);
        memcpy(other_buffer,number+i,number_of_element_to_compare);

        buffer[number_of_element_to_compare]='\0';
        other_buffer[number_of_element_to_compare]='\0';

        printf("number_of_element_to compare: %d\n",number_of_element_to_compare);
        printf("iam comparing %s and %s \n",buffer,other_buffer);*/

        if(number_of_element_to_compare>(length_char/2)){
            return false;
        }


        if(strncmp(number,number+i,number_of_element_to_compare)==0){

            if(number_of_element_to_compare+i==length_char){
                return true;
            }

            i=i+number_of_element_to_compare;
        }else{
            number_of_element_to_compare=i+1;
            i=number_of_element_to_compare;
        }

    }

}


void validate_number(char* number,char* number_two,long long* sum){


    for(long long i= strtoll(number, NULL, 10);i<=strtoll(number_two, NULL, 10);i++){

        char buffer[14];
        sprintf(buffer,"%lld",i);

        //get the length
        size_t length= strlen(buffer);

            //we will look just for impaire numbers
            if(validate_if_correct(buffer)){
                *sum=*sum+i;
                printf("the incorect number is %s\n",buffer);
            }
    }

    printf("\n");



}


void process_numbers(char* buffer,long long* sum){

    char* p=strchr(buffer,'-');

    //getwhats after

    char* number_two=p+1;

    *p='\0';

    char* number_one=buffer;

    //ignore when there is a leading 0

    printf("range now : [%s,%s] \t",number_one,number_two);

    if(*number_one=='0'){
        //printf("this is preceeding by 0 :%s\n",number_one);
        return ;
    }

    if(*number_two=='0'){
        //printf("this is preceeding by 0 :%s\n",number_two);
        return ;
    }


    //then process
    validate_number(number_one,number_two,sum);

}



int getfile_comma(char* buffer,long long* sum){

    char *token=strtok(buffer,",");

    while(token!=NULL){

        char copy_str[100];

        strcpy(copy_str,token);

        process_numbers(copy_str,sum);

        token=strtok(NULL,",");

        //printf("next range\n");
    }

    return 0;
}



int main(){

    long long sum=0;

    printf("day two \n");

    FILE* fd_file=fopen("/mnt/c/Users/Dell/CLionProjects/Advent_of_code_2025/material/inputday2.txt","r");

    if(fd_file==NULL){
        perror("there is an error when opening the file");
        exit(-1);
    }

    //we need to get elementby element
    //did i need to read everything or read part by part
    char buffer[1024];

    //lets just read everything

    char* data=fgets(buffer,1000,fd_file);

    buffer[strlen(buffer)-1]='\0';

    if(data==NULL){
        perror("there is an error when reading");
        exit(-1);
    }

    //proceessing

    getfile_comma(buffer,&sum);

    printf("%lld\n",sum);
    fflush(stdout);





}