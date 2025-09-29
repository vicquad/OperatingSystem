// list/list.c
//
// Implementation for linked list.
//
// <Bipul Gyawali>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() {
  list_t* mylist =  (list_t *) malloc(sizeof(list_t));
  mylist->head = NULL;
}

void list_free(list_t *l) {
  if (l==NULL){
    return;
  }
  node_t *current_node = l->head;
  node_t *next_node_ptr;

  while (current_node != NULL){
    next_node_ptr=current_node->next;
    free(current_node);
    current_node=next_node_ptr;
  }

  l->head=NULL;
}

void list_print(list_t *l) {
  if (l==NULL){
    printf("LIST IS NULL\n");
    return;
  }

  node_t *iterator = l->head;

  if (iterator==NULL){
    printf("LIST IS EMPTY\n");
    return;
  }

  while (iterator!=NULL){
    printf("%d ->",iterator->value);
    iterator=iterator->next;
  }

  printf("NULL\n");
}

char * listToString(list_t *l) {
  char* buf = (char *) malloc(sizeof(char) * 10024);
  char tbuf[20];

node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    curr = curr->next;
    strcat(buf, tbuf);
  }
  strcat(buf, "NULL");
  return buf;
}

int list_length(list_t *l) {
  node_t *iterator=l->head;
  int count=0;

  while (iterator!=NULL){
    count++;
    iterator=iterator->next;
  }
  return count;
 }

void list_add_to_back(list_t *l, elem value) {
  node_t *new_node = (node_t *) getNode(value);

  if (l->head == NULL){
    l->head=new_node;
  } else {
    node_t *iterator =l->head;

    while(iterator->next != NULL){
      iterator=iterator->next;
    }
    iterator->next=new_node;
  }
}
void list_add_to_front(list_t *l, elem value) {
     node_t *cur_node = (node_t *) getNode(value);

     /* Insert to front */
     node_t *head = l->head;  // get head of list

     cur_node->next = head;
     l->head = cur_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  node_t *new_node=(node_t*) getNode(value);

  node_t *iterator=l->head;
  int current_index=0;

  if (index==0){
    list_add_to_front(l,value);
  }else{
    while (iterator!=NULL && current_index<index-1){
      iterator=iterator->next;
      current_index++;
    }
    new_node->next=iterator->next;
    iterator->next=new_node;
  }
}

elem list_remove_from_back(list_t *l) {
  if (l==NULL || l->head == NULL){
    return -1;
  }
  if (l->head->next == NULL){
    elem val =l->head->value;
    free(l->head);
    l->head=NULL;
    return val;
  }

  node_t *iterator = l->head;
  while (iterator->next->next != NULL){
    iterator=iterator->next;
  }

  node_t *last_node=iterator->next;
  elem val = last_node->value;
  iterator->next=NULL;
  free(last_node);

  return val;
 }
elem list_remove_from_front(list_t *l) {
      if (l==NULL || l->head == NULL){
    return -1;
  }

  node_t *node_to_remove=l->head;
  elem val = node_to_remove->value;
  l->head=node_to_remove->next;
  free(node_to_remove);

  return val;
 }
elem list_remove_at_index(list_t *l, int index) {
    if (l==NULL || l->head == NULL){
    return -1;
  }

  if (index==0){
    return list_remove_from_front(l);
  }

  node_t *iterator = l->head;
  int current_index=0;

  while (iterator!=NULL && current_index<index-1){
    iterator=iterator->next;
    current_index++;
  }

  if (iterator==NULL || iterator->next == NULL){
    return -1;
  }

  node_t *node_to_remove = iterator->next;
  elem val = node_to_remove->value;
  iterator->next = node_to_remove->next;
  free(node_to_remove);

  return val;
}

bool list_is_in(list_t *l, elem value) {
  if (l == NULL){
    printf("false\n");
    return false;
  }

  node_t *iterator = l->head;

  while(iterator!=NULL){
    if (iterator->value==value){
      printf("true\n");
      return true;
    }
    iterator=iterator->next;
  }
  printf("false\n");
  return false;
 }
elem list_get_elem_at(list_t *l, int index) {
  if (l==NULL || index<0){
    return -1;
  }
  node_t *iterator =l->head;
  int current_index=0;

  while(iterator!=NULL){
    if (current_index == index){
      return iterator->value;
    }
    iterator=iterator->next;
    current_index++;
  }
  return -1;
 }
int list_get_index_of(list_t *l, elem value) {
  if (l==NULL){
    return -1;
  }
  node_t *iterator = l->head;
  int current_index=0;
  while (iterator!=NULL){
    if (iterator->value == value){
      return current_index;
    }
    iterator = iterator->next;
    current_index++;
  }
  return -1;
 }