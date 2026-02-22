#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10

struct Subject {
    char name[50];
    int priority;
    int weak;
    int progress;
    float hours;
};

const char *quotes[] = {
    "Push yourself, because no one else will.",
    "Small steps daily = Big success.",
    "Consistency beats motivation.",
    "Focus now, relax later.",
    "Your future self will thank you."
};


void auto_detect(struct Subject s[], int n) {
    for (int i = 0; i < n; i++) {
        if (s[i].progress < 40)
            s[i].weak = 1;
    }
}


void predict_score(struct Subject s[], int n) {
    printf("\n PREDICTED PERFORMANCE\n");
    printf("--------------------------------\n");

    for (int i = 0; i < n; i++) {
        int predicted = s[i].progress + (int)(s[i].hours * 2);
        if (predicted > 100) predicted = 100;

        printf("%-15s Expected Score: %d%%\n",
               s[i].name, predicted);
    }
}


void generate_plan(struct Subject s[], int n, int days) {
    float total_weight = 0;

    for (int i = 0; i < n; i++) {
        float weight = (4 - s[i].priority);
        if (s[i].weak) weight += 1.5;
        total_weight += weight;
        s[i].hours = weight;
    }

    if (total_weight == 0) return;

    printf("\n DAILY TIMETABLE\n");
    printf("--------------------------------\n");

    for (int i = 0; i < n; i++) {
        float hrs = (s[i].hours / total_weight) * days * 3;
        s[i].hours = hrs;
        printf("%-15s  %.2f hrs total\n", s[i].name, hrs);
    }
}


void save_file(struct Subject s[], int n) {
    FILE *fp = fopen("study_data.txt", "w");
    if (!fp) {
        printf("Error saving file!\n");
        return;
    }

    fprintf(fp, "%d\n", n);
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s|%d|%d|%d\n",
                s[i].name,
                s[i].priority,
                s[i].weak,
                s[i].progress);
    }

    fclose(fp);
    printf("\n  Data saved successfully.\n");
}


int load_file(struct Subject s[]) {
    FILE *fp = fopen("study_data.txt", "r");
    if (!fp) {
        printf("\n No previous data found !\n");
        return -1;
    }

    int n;
    fscanf(fp, "%d\n", &n);

    for (int i = 0; i < n; i++) {
        fscanf(fp, "%49[^|]|%d|%d|%d\n",
               s[i].name,
               &s[i].priority,
               &s[i].weak,
               &s[i].progress);
    }

    fclose(fp);
    printf("\n Data loaded successfully!\n");
    return n;
}


void show_graph(struct Subject s[], int n) {
    printf("\n PROGRESS GRAPH\n");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < n; i++) {

        
        if (s[i].progress > 100) s[i].progress = 100;
        if (s[i].progress < 0) s[i].progress = 0;

        printf("%-15s | ", s[i].name);

        int bars = s[i].progress / 5;

        for (int j = 0; j < 20; j++) {
            if (j < bars)
                printf("#");
            else
                printf("-");
        }

        printf(" | %d%%\n", s[i].progress);
    }
}


void streak_counter() {
    FILE *fp = fopen("streak.txt", "r");
    int streak = 0;

    if (fp) {
        fscanf(fp, "%d", &streak);
        fclose(fp);
    }

    streak++;

    fp = fopen("streak.txt", "w");
    if (fp) {
        fprintf(fp, "%d", streak);
        fclose(fp);
    }

    printf("\n Study Streak: %d days\n", streak);
}


void show_quote() {
    int r = rand() % 5;
    printf("\n Motivation: %s\n", quotes[r]);
}

int main() {
    srand(time(NULL));

    struct Subject subjects[MAX];
    int n, days, choice;

    printf("SMART STUDY PLANNER BY HIMANSHU KUMAR\n");

    printf("\n1. New Plan\n2. Load Previous\nChoose: ");
    scanf("%d", &choice);
    getchar(); 

    if (choice == 2) {
        n = load_file(subjects);
        if (n <= 0) {
            printf("Starting new plan instead...\n");
            choice = 1;
        }
    }

    if (choice == 1) {
        printf("\nEnter number of subjects: ");
        scanf("%d", &n);
        getchar();

        for (int i = 0; i < n; i++) {
            printf("\nSubject name: ");
            fgets(subjects[i].name, sizeof(subjects[i].name), stdin);
            subjects[i].name[strcspn(subjects[i].name, "\n")] = 0;

            printf("Priority (1=High,2=Medium,3=Low): ");
            scanf("%d", &subjects[i].priority);

            printf("Progress (%%): ");
            scanf("%d", &subjects[i].progress);
            getchar();

            subjects[i].weak = 0;
        }
    }

    auto_detect(subjects, n);

    printf("\nDays left until exam: ");
    scanf("%d", &days);

    generate_plan(subjects, n, days);
    predict_score(subjects, n);
    show_graph(subjects, n);
    streak_counter();
    show_quote();
    save_file(subjects, n);

    printf("\n Notification: Study your weakest subject first today!\n");
    printf("\n Developed by Himanshu Kumar\n");

    return 0;
}