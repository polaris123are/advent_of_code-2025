#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//take number of turns and return where it should be from 0...99
//suppose that the current is 0
//199
int applicate_turns(int number_of_turns){

    int how_much_99=number_of_turns/99;
    int how_we_need_to_reach_99_last=number_of_turns%99;  //this will be less than 99


    if(how_much_99>how_we_need_to_reach_99_last){

        int number =how_much_99-how_we_need_to_reach_99_last-1;
        return 99-number;

    }else if(how_much_99<how_we_need_to_reach_99_last){
        int number =how_we_need_to_reach_99_last-how_much_99;
        return number;
    }else{
        return 0;
    }



    return 0;
}




int main() {
    printf("advent of code 2025!\n");
    int current_value=50;
    int number_of_zeroes=0;

    //read from a file

    FILE * fd_file=fopen("/mnt/c/Users/Dell/Desktop/advent_of_code_material/input.txt","r");

    if(fd_file==NULL){
        perror("there is an error when connecting to The FILE");
        exit(-1);
    }

    //how much the buffer could be
    char buffer[10];

    //we need to read intil we find like
    while (fgets(buffer,10,fd_file)){


        //the size of how much we read
        size_t size=strlen(buffer);
        //the last element should be \n replace it with \0
        buffer[size-1]='\0';
        //the first element is the where to return
        //get the direction
        char direction=buffer[0];
        //number of turns
        int number_of_turns=atoi(buffer+1);
        //here we decide whats to do

        if(direction=='R'){
            //lets work with the right first
           current_value=applicate_turns(current_value+number_of_turns);
        }else if(direction=='L'){
            current_value=applicate_turns(current_value-number_of_turns);
        }

        if(current_value==0){
            number_of_zeroes++;
        }
    }

    printf("%d",number_of_zeroes);

    return 0;




}
