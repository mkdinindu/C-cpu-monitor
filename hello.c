#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void get_cpu_times(unsigned long long *idle, unsigned long long *total){
    FILE *fp = fopen("/proc/stat", "r");
    if(!fp){
        perror("Failed to open /proc/stat");
        exit(1);
    }
    char line[256];
    fgets(line, sizeof(line), fp);
    fclose(fp);

    unsigned long long user, nice, system, idle_time, iowait, irq, softirq, steal;

    sscanf(line, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &user, &nice, &system, &idle_time, &iowait, &irq, &softirq, &steal);

    *idle = idle_time + iowait;
    *total = *total = user + nice + system + idle_time + iowait + irq + softirq + steal;

}

int main(){
    unsigned long long idle1, total1;
    unsigned long long idle2, total2;


    while(1){
        get_cpu_times(&idle1, &total1);
        sleep(1);
        get_cpu_times(&idle2, &total2);

        unsigned long long idle_diff = idle2 - idle1;
        unsigned long long total_diff = total2 - total1;


        double usage = (1.0 - (double)idle_diff / total_diff) * 100.0;

        printf("CPU Usage: %2f%%\n", usage);
        fflush(stdout);
    }
    return 0;
}