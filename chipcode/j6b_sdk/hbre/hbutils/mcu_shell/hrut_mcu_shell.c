/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#define LOG_PATH "/sys/class/remoteproc/remoteproc0/log"
#define SHELL_PATH "/sys/class/remoteproc/remoteproc0/shell"
#define INPUT_BUFFER_SIZE (0x400)
#define OUTPUT_BUFFER_SIZE (0x1800)
int main() {
  int fd = -1;
  char input[INPUT_BUFFER_SIZE];
  char output[OUTPUT_BUFFER_SIZE];
  if (fork() == 0) {
    while (1) {
      fd = open(LOG_PATH, O_RDONLY);
      if (fd == -1) {
        perror("Failed to open log node");
        exit(1);
      }
      memset(output, 0, sizeof(output));
      ssize_t ret = read(fd, output, OUTPUT_BUFFER_SIZE - 1);
      if (ret == -1) {
        perror("Failed to read log");
        break;
      }
      write(STDOUT_FILENO, output, ret);
      close(fd);
    }
    exit(0);
  }
  fd = open(SHELL_PATH, O_WRONLY);
  if (fd == -1) {
    perror("Failed to open device");
    return -1;
  }
  while (1) {
    printf("horizon mcu >> ");
    fflush(stdout);
    fgets(input, sizeof(input), stdin);
    if (strncmp(input, "run ", 4) == 0) {
      char *script = input + 4;
      script[strcspn(script, "\n")] = '\0';
      pid_t pid = fork();
      if (pid == 0) {
        close(STDOUT_FILENO);
        dup2(fd, STDOUT_FILENO);
        execlp("sh", "sh", script, NULL);
        perror("Failed to execute script");
        exit(1);
      } else if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
      } else {
        perror("Failed to fork");
      }
    } else {
      ssize_t ret = write(fd, input, strlen(input));
      if (ret == -1) {
        perror("Failed to write command");
        break;
      } else if (ret == 0) {
        break;
      }
    }
    if (strcmp(input, "exit") == 0) {
      break;
    }
  }
  return 0;
}

