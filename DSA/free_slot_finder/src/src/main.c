#include <stdio.h>
#include <string.h>
#include "timetable.h"
#include "structures.h"

static Day day_from_int(int x){ return (Day)x; }

int main(){
    Timetable* tt = tt_create();
    if(!tt){ fprintf(stderr, "Failed to create timetable.\n"); return 1; }

    while(1){
        printf("\n1) Add  2) Remove  3) CheckFree  4) FindFree  0) Exit\n> ");
        int ch; if(scanf("%d",&ch)!=1) break;
        if(ch==0) break;

        if(ch==1){
            Session s;
            printf("Course: ");  scanf("%31s", s.course);
            printf("Teacher: "); scanf("%31s", s.teacher);
            printf("Room: ");    scanf("%15s", s.room_id);
            int d;              printf("Day(0=Mon..6): "); scanf("%d",&d); s.day=day_from_int(d);
            printf("Start HH MM: "); scanf("%d %d",&s.start.hour,&s.start.min);
            printf("Duration(min): "); scanf("%d",&s.duration_min);

            if(tt_add_session(tt,s)) printf("Added ✅\n"); else printf("Clash → queued 🕒\n");
        }
        else if(ch==2){
            char room[16]; int d; Time t;
            printf("Room Day HH MM: ");
            scanf("%15s %d %d %d", room,&d,&t.hour,&t.min);
            printf(tt_remove_session(tt,room,day_from_int(d),t) ? "Removed ✅\n" : "Not found ❌\n");
        }
        else if(ch==3){
            char room[16]; int d; Time t; int dur;
            printf("Room Day HH MM Dur: ");
            scanf("%15s %d %d %d %d", room,&d,&t.hour,&t.min,&dur);
            printf(tt_is_free(tt,room,day_from_int(d),t,dur) ? "FREE ✅\n" : "OCCUPIED ❌\n");
        }
        else if(ch==4){
            char room[16]; int d; int ws,we,dur;
            printf("Room Day windowStartMin windowEndMin Dur: ");
            scanf("%15s %d %d %d %d", room,&d,&ws,&we,&dur);
            int ans = tt_find_free(tt,room,day_from_int(d),ws,we,dur);
            if(ans<0) printf("No slot ❌\n");
            else printf("Start at %02d:%02d ✅\n", ans/60, ans%60);
        }
        else {
            printf("Invalid option.\n");
        }
    }

    tt_free(tt);
    return 0;
}
