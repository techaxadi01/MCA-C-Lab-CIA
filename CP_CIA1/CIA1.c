#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

int main(){
    int n,i,j,k,t_ind,l_ind;
    float marks[50][7];
    float total,avg,min,max;
    char t_name[50],l_name[50],std_ID[50];
    int spl_char, ID_d=0,ID_U=0;
    char std[50][2][50];
    char x,y[50];

    printf("Enter no of students : \n");
    scanf("%d",&n);

    for(i=0;i<n;i++){
        while (!(ID_d)||!(ID_U)){
            printf("Enter Student ID : \n");
            scanf("%s",std_ID);
            
            
            ID_d = 0;
			ID_U = 0;
			
			for (j = 0; j < strlen(std_ID); j++)
			{
			    if (isupper(std_ID[j]))
			        ID_U = 1;
			
			    if (isdigit(std_ID[j]))
			        ID_d = 1;
			}
			
			if (!ID_d || !ID_U)
			{
			    printf("Invalid ID\n");
			}
        }

        strcpy(std [i][0],std_ID);

        total = 0.0;
        printf("Enter marks for 5 subjects :\n");
        for (j=0;j<5;j++){
            scanf("%f", &marks[i][j]);
            total += marks[i][j];
        }
        avg = total/5;
        marks[i][5] = total;
        marks[i][6] = avg;
        
        if (avg > 75.0){
            strcpy(std[i][1],"Distinction"); // Changed
        }
        else if((avg > 60.0) && (avg <=75.0)){
            strcpy(std[i][1], "First Class"); // Changed
        }
        else if((avg > 40.0) && (avg <=60.0)){
            strcpy(std[i][1], "Pass"); // Changed
        }
        else{
            strcpy(std[i][1], "Fail"); // Changed
        }
    }

    max = 0.0;
    min = 100.0;
    for(i=0;i<n;i++){
        if (max <= marks[i][6]){
            t_ind=i;
            max = marks[i][6];
        }
        if (min >= marks[i][6]){
            l_ind = i;
            min = marks[i][6];
        }
    }

    for(i=0;i<n;i++){
    	strcpy(std_ID,std[i][0]);
        for(j=0;j<strlen(std_ID);j++){
            strcpy(x, tolower(std[i][0][j])); // Changed
            if (!isalnum(x)){
                    spl_char = 1;
                    break;
                }
        }
	}

	printf("Student with highest marks : ");
	printf("%s (marks = %.2f) \n",std[t_ind][0],marks[t_ind][5]);
    printf("Student with lowest marks : ");
	printf("%s (marks = %.2f) \n",std[l_ind][0],marks[l_ind][5]);

    printf("Student with special char in ID = %d",spl_char);

    printf("ID \t marks1 \t marks2 \t marks3 \t marks4 \t marks5 \t total \t avergae \t class \n");
    for(i=0;i<n;i++){
    	printf("%s \t %.1f \t %.1f \t %.1f \t %.1f \t %.1f \t %.2f \t %.2f \t %s",std[i][0],marks[i][0],marks[i][1],marks[i][2],marks[i][3],marks[i][4],marks[i][5],marks[i][6],std[i][1]);
	}
	
    return 0;
}

