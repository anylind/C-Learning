#include <assert.h>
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
void test(struct node *);
int remove_node(struct node **, size_t);

int main(void) {
  struct node *foo = NULL;

  test(foo);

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
    return 1;
  }
  (*head)->prev = new_node;
  new_node->next = *head;
  *head = new_node;
  return 1;
}

void print_reverse(struct node *head) {
  if (head)
    while (head->next)
      head = head->next;

  while (head != NULL) {
    printf("%d\n", head->data);
    head = head->prev;
  }
}

int remove_node(struct node **head, size_t index) {
  if (head == NULL || *head == NULL)
    return 0;
  size_t count = 0;
  struct node *tmp = *head;

  while (tmp->next && count < index) {
    tmp = tmp->next;
    ++count;
  }
  if (count != index)
    return 0;

  if (!tmp->prev)
    *head = tmp->next;

  if (tmp->prev)
    tmp->prev->next = tmp->next;
  if (tmp->next)
    tmp->next->prev = tmp->prev;
  free(tmp);
  return 1;
}

void test(struct node *foo) {
  remove_node(&foo, 0);
  print_list(foo);
  sum(foo);
  length(foo);
  print_reverse(foo);

  if (!append(&foo, 20)) {
    fprintf(stderr, "append failed\n");
    destroy(&foo);
    return;
  }

  if (!prepend(&foo, 10)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return;
  }
  destroy(&foo);
  foo = create_node(10);
  if (!foo) {
    fprintf(stderr, "failed to create node.\n");
    return;
  }
  printf("removing idx 0\n");
  print_list(foo);
  remove_node(&foo, 0);
  printf("printing:\n");
  print_list(foo);
  printf("sum rsult: %d\n", sum(foo));
  printf("length result: %d\n", length(foo));
  print_reverse(foo);

  if (!append(&foo, 20)) {
    fprintf(stderr, "append failed\n");
    destroy(&foo);
    return;
  }

  if (!prepend(&foo, 30)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return;
  }
  print_list(foo);

  printf("sum rsult: %d\n", sum(foo));
  printf("length result: %d\n", length(foo));
  printf("removing. idx 1\n");
  remove_node(&foo, 1);
  print_list(foo);

  printf("pre appending 40\n");
  if (!prepend(&foo, 40)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return;
  }
  printf("pre appending 50\n");
  if (!prepend(&foo, 50)) {
    fprintf(stderr, "preappend failed\n");
    destroy(&foo);
    return;
  }
  remove_node(&foo, 1);
  assert(foo->data == 50);
  assert(foo->next->data == 30);
  assert(foo->next->prev == foo);
  int result = remove_node(&foo, 100);
  assert(result == 0);
  assert(foo != NULL);
  assert(foo->next != NULL);
  assert(foo->data == 50);
  assert(foo->next->data == 30);
  assert(foo->next->prev == foo);
  assert(foo->next->next == NULL);
  printf("removing. idx 0\n");
  remove_node(&foo, 0);
  print_list(foo);

  printf("removing. idx 1\n");
  remove_node(&foo, 1);
  print_list(foo);

  printf("cleared.\n");
  destroy(&foo);
  print_list(foo);
  remove_node(&foo, 1);
}
