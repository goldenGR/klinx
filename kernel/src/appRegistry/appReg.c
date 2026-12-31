#define NULL ((void *)0)
#define REGISTERAPPSCOUNT 32

struct app{
    int ID;
    char* name;
    void (*entry)(void);
};

struct app reggisteredApps[REGISTERAPPSCOUNT];
int appCount=0;

int reggisterApp(char* name, void (*entry)(void)){
    if (appCount == 32){
        return 3;
    }

    appCount++;
    struct app APP  = {};
    APP.ID          = appCount;
    APP.name        = name;
    APP.entry       = entry; 
    reggisteredApps[appCount] = APP;
    return 1;
}

int callApp(int id){
    if (0 < id || id > REGISTERAPPSCOUNT - 1){
        return -1;
    }

    void (*toCall)(void) = reggisteredApps[id].entry;
    
    if (toCall == NULL){
        return -1;
    }
    toCall();
}