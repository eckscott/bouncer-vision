#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "lib/buttons.h"
#include "lib/camera.h"
#include "lib/colors.h"
#include "lib/device.h"
#include "lib/display.h"
#include "lib/fonts/fonts.h"
#include "lib/image.h"
#include "lib/log.h"

#define VIEWER_FOLDER "viewer/"
#define MAX_ENTRIES 8
#define MAX_TEXT_SIZE 400
#define MAX_FILE_NAME 100

// Colors — Feel free to change these to fit your preference
#define BACKGROUND_COLOR WHITE
#define FONT_COLOR BLACK
#define SELECTED_BG_COLOR BYU_BLUE
#define SELECTED_FONT_COLOR BYU_LIGHT_SAND

// Makes sure to deinitialize everything before program close
void intHandler(int dummy) {
    log_info("Exiting...");
    display_exit();
    exit(0);
}

int get_entries(char *folder, char entries[][MAX_FILE_NAME]) {
    DIR *dp;
    dp = opendir(folder);

    if (dp == NULL) {
        printf("Folder is empty\n");
        return 0;
    }

    struct dirent *entry;
    int count = 0;

    while ((entry = readdir(dp)) != NULL) {
        char fileType[MAX_FILE_NAME];
        strcpy(fileType, entry->d_name);
        size_t len = strlen(fileType);
        if (len >= 4) {
            if (strncmp((fileType + len) - 4, ".bmp", 4) == 0) {
                strcpy(entries[count], entry->d_name);
                count++;
            }
            if (strncmp((fileType + len) - 4, ".log", 4) == 0) {
                strcpy(entries[count], entry->d_name);
                count++;
            }
        }
    }
    closedir(dp);
    return count;
}

void draw_menu(char entries[][MAX_FILE_NAME], int num_entries, int selected) {
    for (int i = 1; i <= num_entries; i++) {
        display_draw_string(4, (i * 16) - 12, entries[i - 1], &Font8, BACKGROUND_COLOR, FONT_COLOR);
    }
    display_draw_rectangle(0, (selected * 16) - 16, 128, (selected * 16), SELECTED_BG_COLOR, true,
                           1);
    display_draw_string(4, (selected * 16) - 12, entries[selected - 1], &Font8, SELECTED_BG_COLOR,
                        SELECTED_FONT_COLOR);
}

void draw_file(char *folder, char *file_name) {
    char fileType[MAX_FILE_NAME] = {};
    strcpy(fileType, file_name);
    size_t len = strlen(fileType);
    char folderFileNames[MAX_FILE_NAME + 10] = VIEWER_FOLDER;
    strcat(folderFileNames, file_name);

    if (strncmp((fileType + len) - 4, ".log", 4) == 0) {
        FILE *fp;
        log_info("%s\n", fileType);
        fp = fopen(folderFileNames, "r");

        if (fp == NULL) {
            printf("File is empty\n");
        }
        char filestuff[MAX_TEXT_SIZE];
        fread(filestuff, 1, MAX_TEXT_SIZE, fp);
        fclose(fp);
        display_clear(BACKGROUND_COLOR);
        display_draw_string(2, 2, filestuff, &Font8, BACKGROUND_COLOR, FONT_COLOR);
    }
    if (strncmp((fileType + len) - 4, ".bmp", 4) == 0) {
        display_draw_image(folderFileNames);
    }
}

int main(void) {
    signal(SIGINT, intHandler);

    log_info("Starting...");

    char entries[MAX_ENTRIES][MAX_FILE_NAME] = {0};

    display_init();
    buttons_init();

    int num_entries = get_entries(VIEWER_FOLDER, entries);

    display_clear(BACKGROUND_COLOR);
    int fileNumber = 1;
    draw_menu(entries, num_entries, fileNumber);

    while (true) {
        delay_ms(200);

        if (button_up() == 0) {
            if (fileNumber == 1) {
                fileNumber = num_entries + 1;
            }
            display_clear(BACKGROUND_COLOR);
            fileNumber--;
            draw_menu(entries, num_entries, fileNumber);
            while (button_up() == 0) {
                delay_ms(1);
            }
        }
        if (button_down() == 0) {
            if (fileNumber == num_entries) {
                fileNumber = 0;
            }
            display_clear(BACKGROUND_COLOR);
            ++fileNumber;
            draw_menu(entries, num_entries, fileNumber);
        }
        if (button_right() == 0) {
            log_info("test1");
            draw_file(VIEWER_FOLDER, entries[fileNumber - 1]);
            delay_ms(2000);
            display_clear(BACKGROUND_COLOR);
            draw_menu(entries, num_entries, fileNumber);
        }
        if (button_center() == 0) {
            display_clear(BACKGROUND_COLOR);
            display_draw_string(4, 16, "Smile boi you are on camera", &Font16, BACKGROUND_COLOR,
                                FONT_COLOR);
            uint8_t *my_new_buf = malloc(sizeof(uint8_t) * IMG_SIZE);
            camera_capture_data(my_new_buf, IMG_SIZE);
            camera_save_to_file(my_new_buf, IMG_SIZE, "viewer/doorbell.bmp");

            num_entries = get_entries(VIEWER_FOLDER, entries);
            display_clear(BACKGROUND_COLOR);
            display_draw_image("viewer/doorbell.bmp");

            Bitmap imageCopy;
            create_bmp(&imageCopy, my_new_buf);
            free(my_new_buf);

            while (true) {
                if (button_right() == 0) {
                    reset_pixel_data(&imageCopy);
                    remove_color_channel(RED_CHANNEL, &imageCopy);
                    display_draw_image_data(imageCopy.pxl_data, 128, 128);
                }
                if (button_left() == 0) {
                    reset_pixel_data(&imageCopy);
                    remove_color_channel(BLUE_CHANNEL, &imageCopy);
                    display_draw_image_data(imageCopy.pxl_data, 128, 128);
                }
                if (button_up() == 0) {
                    reset_pixel_data(&imageCopy);
                    remove_color_channel(GREEN_CHANNEL, &imageCopy);
                    display_draw_image_data(imageCopy.pxl_data, 128, 128);
                }
                if (button_down() == 0) {
                    reset_pixel_data(&imageCopy);
                    or_filter(&imageCopy);
                    display_draw_image_data(imageCopy.pxl_data, 128, 128);
                }
                if (button_center() == 0) {
                    display_clear(BACKGROUND_COLOR);
                    draw_menu(entries, num_entries, fileNumber);
                    destroy_bmp(&imageCopy);
                    break;
                }
            }
        }
    }
    return 0;
}
