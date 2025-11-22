#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DIRECTORY 4

//argv[1] will hold the name of the specified directory to search
void current_dir();
void recur_dir(int indent, char * pathname);

int main(int argc, char *argv[]){

  //Prints current directory if no arg or too many args given
  if(argc!=2){
	   current_dir();
     exit(0);
  }

  //Prints specified dir and all its contents
  else{
     recur_dir(0, argv[1]);
     current_dir();
     exit(0);
  }
}

void current_dir(){

	struct dirent **filenames;
	int num_files = scandir(".",&filenames,NULL,alphasort);

	//Catches an error with scandir
        if (num_files == -1){
	        printf("%s\n", "tuls: cannot open directory");
          exit(1);
        }

	//decrements the index and prints the name if its not ".." or "."
	printf("[Current Directory]\n");
        while(num_files-- && (strcmp(filenames[num_files]->d_name,".."))){
		      printf("-%s\n", filenames[num_files]->d_name);
          free(filenames[num_files]);
        }
}

void recur_dir(int indent, char * pathname){

    struct dirent *recur_file_names;
    DIR* directory;
    directory = opendir(pathname);

    //Catches errors with opening a dir
    if(directory == NULL){
      printf("%-s\n", "tuls: cannot open directory\n");
      exit(1);
    }

    else{
        for(int j = 0; j<indent*4; j++){
           printf(" ");
        }

	   printf("[%s]\n", pathname);

	   while((recur_file_names = readdir(directory)) !=NULL){

           //Prints the name of the file / dir if its not a . or ..
           if(((strcmp(recur_file_names->d_name, ".") && ((strcmp(recur_file_names->d_name, "..")))))){
		           for(int i = 0; i<indent*4; i++){
                   printf("_");
                }

          	 printf("-%s\n", recur_file_names->d_name);
           }

      //If the next item is a dir and not "." or "..", pass that dir to this function recursively
	    if((recur_file_names->d_type == DIRECTORY) && (((strcmp(recur_file_names->d_name,".")) && (strcmp(recur_file_names->d_name, ".."))))){

              /*Temppath is used to pass the pass to the recursive function without interfering
              will the previous interations of recursion*/
              char temppath[30] = "";
              strcat(temppath, pathname);
              strcat(temppath, "/");

              //Tempind is set to avoid conflict with the previous recursive iterations
              int tempindent = indent+1;

              /* Once this point is reached, it is assumed that we are going down another
              directory level, so tempindent is incremented by one prior to this function call

              The path we are passing through to the function is temppath (current directory we are
              in with an added '/' at the end) concatinated with recur_file_names->d_name (the name
              of the dir we plan on searching) */
              recur_dir(tempindent, strcat(temppath, recur_file_names->d_name));
            }
        }
    }
}
