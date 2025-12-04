/*-
 * main.c
 * Minishell C source
 * Shows how to use "obtain_order" input interface function.
 *
 * Copyright (c) 1993-2002-2019, Francisco Rosales <frosal@fi.upm.es>
 * Todos los derechos reservados.
 *
 * Publicado bajo Licencia de Proyecto Educativo Práctico
 * <http://laurel.datsi.fi.upm.es/~ssoo/LICENCIA/LPEP>
 *
 * Queda prohibida la difusión total o parcial por cualquier
 * medio del material entregado al alumno para la realización
 * de este proyecto o de cualquier material derivado de este,
 * incluyendo la solución particular que desarrolle el alumno.
 *
 * DO NOT MODIFY ANYTHING OVER THIS LINE
 * THIS FILE IS TO BE MODIFIED
 */

#include <stddef.h>			/* NULL */
#include <stdio.h>			/* setbuf, printf */
#include <stdlib.h>

#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

#define OK 0
#define ERROR  -1
#define BLUE     "\033[34m"
#define GREEN   "\033[32m"
#define RESET   "\033[0m"

extern int obtain_order();		/* See parser.y for description */

enum commands {cd,limit,ls,set,umsk};
char* commands[] = {"cd","limit","ls","set","umask"};

/**Revisa si el comando está dentro de los posibles*/
int comm_srch(char* comm){
	int i;
	for(i=0;i<5;i++){
		if(strcmp(comm,commands[i])==0){
			return i;
		}
	}
	return ERROR;
}

char* tipo(__mode_t mode){
	if(S_ISDIR(mode)){
		return "directorio";
	}
	else if(S_ISREG(mode)){
		return "fichero	";
	}
	else if(S_ISLNK(mode)){
		return "Enlace simbólico";
	}
	else if(S_ISCHR(mode)){
		return "de Caracteres";
	}
	else if(S_ISBLK(mode)){
		return "de Bloques";
	}
	else if(S_ISFIFO(mode)){
		return "Pipe o FIFO";
	}
	else{
		return "UNKNOWN";
	}
}

/**Tratamiento del mandato cd */
void do_chdir(int argc, char* argv[]){
	if(argc==0){
		char* HOME = getenv("HOME");
		chdir(HOME);
	}
	else if(argc==1){
		if(strcmp(argv[1],"~")==0){
			chdir(getenv("HOME"));
			return;
		}
		int res = chdir(argv[1]);
		if(res == -1){
			fprintf(stderr,"Couldn't resolve path: %s\n",argv[1]);
		}
	}
	else{
		fprintf(stderr,"Incorrect number of arguments\n");
	}
}

/**Tratamiento del mandato ls (auxiliar) */
void do_ls(){
	struct dirent* dir;
	struct stat* d_stat=malloc(256);
	DIR* dp = opendir((getcwd(NULL,0)));
	fprintf(stdout,"i-node		tipo				name\n\n");
	while((dir = readdir(dp))!=NULL){
		unsigned long i_node = dir->d_ino;
		char* name = dir->d_name;
		stat(name,d_stat);
		__mode_t mode = d_stat->st_mode;
		fprintf(stdout,"%lu		%s			%s\n",i_node,tipo(mode),dir->d_name);		
	}
	free(d_stat);
}

unsigned int valor(char* str){
	int i;char dig; unsigned int sum=0;
	for(i=0;(dig=str[i]) ;i++){
		sum=sum*10+(dig-48);
	}
	fprintf(stdout,"%u\n",sum);
	return sum;
}

unsigned int valor_oct(char* str){
	int i;char dig;unsigned int sum=0;
	for(i=0;(dig=str[i]);i++){
		if(0<=(dig-48) && (dig-48)<8){
			sum=sum*8+(dig-48);
		}
		else{
			fprintf(stderr,"Octal number out of range\n");
			return 255;
		}
	}
	fprintf(stdout,"%u\n",sum);
	return sum;
}

/**Tratamiento del mandato umask*/
void do_umask(int argc, char* new_mask_str){
	if(argc==0){
		__mode_t mask_ant = umask(0);
		fprintf(stdout,"%o\n",mask_ant);
		umask(mask_ant);
	}
	else if(argc==1){
		__mode_t mask = valor_oct(new_mask_str);
		if(mask==255)return;
		__mode_t mask_ant = umask(mask);
		fprintf(stdout,"umask %o -> %o\n",mask_ant,mask);
	}	
}

int main(void)
{
	char ***argvv = NULL;
	int argvc;
	char **argv = NULL;
	int argc;
	char *filev[3] = { NULL, NULL, NULL };
	int bg;
	int ret;

	/**Mi variable*/
	char* path;

	setbuf(stdout, NULL);			/* Unbuffered */
	setbuf(stdin, NULL);

	while (1) {
		path = getcwd(NULL,0);
		fprintf(stderr, GREEN"msh:"BLUE"%s"RESET"$",path);	/* Prompt */
		ret = obtain_order(&argvv, filev, &bg);
		if (ret == 0) break;		/* EOF */
		if (ret == -1) continue;	/* Syntax error */
		argvc = ret - 1;		/* Line */
		if (argvc == 0) continue;	/* Empty line */

		/*Mi código*/
	
		argvc=0;
		argv=argvv[argvc];
		argc=0;
		while(argv[argc+1]){
			argc++;
		}
		switch(comm_srch(argv[0])){
			case cd:
				do_chdir(argc,argv);
				break;

			case ls:
				do_ls();
				break;

			case umsk:
				do_umask(argc,argv[1]);
				break;

			case limit:
				
				break;

			case set:

				break;
			default:
				fprintf(stderr,"Commando %s no encontrado\n",argv[0]);
				break;
		}
		
		//TODO: man glob
		

#if 1
/*
 * LAS LINEAS QUE A CONTINUACION SE PRESENTAN SON SOLO
 * PARA DAR UNA IDEA DE COMO UTILIZAR LAS ESTRUCTURAS
 * argvv Y filev. ESTAS LINEAS DEBERAN SER ELIMINADAS.
 *
		for (argvc = 0; (argv = argvv[argvc]); argvc++) {
			for (argc = 0; argv[argc]; argc++)

			printf("%s argvc: %d	argc: %d\n", argv[argc],argvc,argc);
			printf("\n");
		}
		if (filev[0]) printf("< %s\n", filev[0]);/* IN *
		if (filev[1]) printf("> %s\n", filev[1]);/* OUT *
		if (filev[2]) printf(">& %s\n", filev[2]);/* ERR *
		if (bg) printf("&\n");
 /* FIN DE LA PARTE A ELIMINAR*/

#endif
	}
	exit(0);
	return 0;
}