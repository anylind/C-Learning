#include <stdio.h>
#include <stdlib.h>

struct node {
  int data;
  struct node *next;
  struct node *prev;
};

struct node *create_node(int);
int sum(struct node *);
int length(struct node *);
int append(struct node **, int);
int prepend(struct node **, int);
void print_list(struct node *);
void destroy(struct node **);
void print_reverse(struct node *);
int test(struct node *);
int remove_node(struct node **, size_t);

int main(void) {
  struct node *foo = NULL;
  int result = test(foo);
  if (result == 1)
    printf("test: OK\n");
  else
    return result;

  destroy(&foo);
  printf("foo: %p\n", (void *)foo);

  return 0;
}

struct node *create_node(int value) {
  struct node *p = malloc(sizeof(*p));
  if (!p)
    return NULL;
  p->data = value;
  p->next = NULL;
  p->prev = NULL;
  return p;
}

void print_list(struct node *head) {
  struct node *var;
  for (var = head; var != NULL; var = var->next) {
    printf("Value: %d\n", var->data);
  }
}

int append(struct node **head, int value) {
  if (!head)
    return 0;
  if (*head == NULL) {

    struct node *new_head = create_node(value);
    if (!new_head)
      return 0;
    *head = new_head;
    return 1;
  }

  struct node *var = *head;
  while (var->next != NULL)
    var = var->next;
  struct node *new = create_node(value);
  if (!new)
    return 0;

  new->prev = var;
  var->next = new;

  printf("Appended new node '%d'\n", value);

  return 1;
}

int sum(struct node *head) {
  struct node *var;
  int result = 0;
  for (var = head; var != NULL; var = var->next) {
    result += var->data;
  }
  return result;
}

int length(struct node *head) {
  struct node *var;
  int result = 0;
  for (var = head; var != NULL; var = var->next) {
    ++result;
  }
  return result;
}

void destroy(struct node **head) {
  if (!head)
    return;

  while (*head != NULL) {
    struct node *next = (*head)->next;
    free(*head);
    *head = next;
  }
}

int prepend(struct node **head, int value) {
  if (!head)
    return 0;

  struct node *new_node = create_node(value);
  if (!new_node)
    return 0;
  if (*head == NULL) {
    *head = new_node;
    printf("Pre appended node: '%d'\n", value);
    return 1;
  }
  (*head)->prev = new_node;
  new_node->next = *head;
  *head = new_node;
  printf("Pre appended node: '%d'\n", value);
  return 1;
}

void print_reverse(struct node *head) {
  if (head)
    while (head->next)
      head = head->next;

  printf("Start reverse.\n");
  while (head != NULL) {
    printf("\t%d\n", head->data);
    head = head->prev;
  }
  printf("End reverse.\n");
}

int remove_node(struct node **head, size_t index) {
  if (!head)
    return 0;
  size_t count = 0;
  struct node *tmp = *head;

  while (tmp->next && count < index) {
    tmp = tmp->next;
    ++count;
  }
  if (count != index)
    return 0;

  printf("removing node: '%d' in index: '%zu'\n", tmp->data, count);

  if (!tmp->prev) {
    if (tmp->next) {
      tmp->next->prev = NULL;
      struct node *cur_head = tmp->next;
      free(tmp);
      *head = cur_head;

      return 1;
    }
    free(tmp);
    *head = NULL;
    return 1;
  }

  if (!tmp->next) {
    tmp->prev->next = NULL;
    free(tmp);
    return 1;
  }
  tmp->next->prev = tmp->prev;
  tmp->prev->next = tmp->next;
  free(tmp);
  return 1;
}

int test(struct node *foo) {
  print_list(foo);
  sum(foo);
  length(foo);
  print_reverse(foo);

  if (!append(&foo, 20)) {
    fprintf(stderr, "append failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }

  if (!prepend(&foo, 10)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }
  destroy(&foo);
  foo = create_node(10);
  if (!foo) {
    fprintf(stderr, "failed to create node.\n");
    return EXIT_FAILURE;
  }
  print_list(foo);
  printf("sum rsult: %d\n", sum(foo));
  printf("length result: %d\n", length(foo));
  print_reverse(foo);

  if (!append(&foo, 20)) {
    fprintf(stderr, "append failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }

  if (!prepend(&foo, 30)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }
  print_list(foo);

  printf("sum rsult: %d\n", sum(foo));
  printf("length result: %d\n", length(foo));
  if (remove_node(&foo, 2))
    printf("removed successfuly.\n");

  print_reverse(foo);
  if (!prepend(&foo, 40)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }
  if (!prepend(&foo, 50)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return EXIT_FAILURE;
  }
  print_list(foo);
  remove_node(&foo, 0);
  print_list(foo);
  remove_node(&foo, 1);
  print_list(foo);
  destroy(&foo);
  return 1;
}
