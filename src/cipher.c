#include <stdio.h>
#include <stdbool.h>

static int read_and_print_file(const char *path) {
  if (path == NULL) {
    return -1;  // early argument check allowed
  }

  int result = -1;
  FILE *file = fopen(path, "r");
  if (file != NULL) {
    char buffer[4096];
    size_t bytes_read = 0U;
    bool printed_anything = false;

    while (1) {
      bytes_read = fread(buffer, 1U, sizeof(buffer), file);
      if (bytes_read > 0U) {
        size_t bytes_written = fwrite(buffer, 1U, bytes_read, stdout);
        (void)bytes_written;  // suppress unused warning if stdout errors are ignored
        printed_anything = true;
      }
      if (bytes_read < sizeof(buffer)) {
        if (feof(file) != 0) {
          // reached EOF
        } else if (ferror(file) != 0) {
          printed_anything = false;  // treat as error
        }
        break;  // single loop exit
      }
    }

    if (printed_anything) {
      result = 0;
    }

    (void)fclose(file);
  }

  return result;  // single return point
}

int main(void) {
  int status_code = 0;
  bool running = true;

  while (running) {
    int menu_option = 0;
    if (scanf("%d", &menu_option) != 1) {
      // invalid input
      // As per spec, print n/a and continue waiting for next input
      // but avoid infinite loop on EOF: if EOF, stop running without extra output
      if (feof(stdin) != 0) {
        running = false;  // single loop exit path via condition
      } else {
        printf("n/a\n");
      }
      continue;
    }

    if (menu_option == -1) {
      running = false;  // exit program
    } else if (menu_option == 1) {
      char path[4096];
      if (scanf("%4095s", path) != 1) {
        printf("n/a\n");
      } else {
        int rc = read_and_print_file(path);
        if (rc != 0) {
          printf("n/a");
        }
        printf("\n");  // newline after completing menu item
      }
    } else {
      // Unknown menu option
      printf("n/a\n");
    }
  }

  return status_code;  // single return
}
