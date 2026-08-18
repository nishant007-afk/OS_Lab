#include <stdio.h>

int main() {
    int p[] = {1,2,3,4};
    int bt[] = {10,5,8,6};
    int pr[] = {3,1,4,2};
    int wt[4], tat[4];

    for(int i=0;i<3;i++){
        for(int j=i+1;j<4;j++){
            if(pr[i]>pr[j]){
                int temp;

                temp=pr[i];
                pr[i]=pr[j];
                pr[j]=temp;

                temp=bt[i];
                bt[i]=bt[j];
                bt[j]=temp;

                temp=p[i];
                p[i]=p[j];
                p[j]=temp;
            }
        }
    }

    wt[0]=0;

    for(int i=1;i<4;i++)
        wt[i]=wt[i-1]+bt[i-1];

    printf("Process\tPriority\tBurst\tWaiting\tTurnaround\n");

    for(int i=0;i<4;i++){
        tat[i]=wt[i]+bt[i];
        printf("P%d\t%d\t\t%d\t%d\t%d\n",p[i],pr[i],bt[i],wt[i],tat[i]);
    }

    return 0;
}