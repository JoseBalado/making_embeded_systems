#include <stdio.h>

// Forward declaration so the vtable knows what 'struct Animal' is
struct Animal;

// 1. THE VTABLE: One shared struct holding all the function pointers
struct AnimalVTable {
  void (*speak)(struct Animal* self);
  void (*eat)(struct Animal* self);
};

// 2. THE OBJECT: Holds data + just ONE pointer to the shared vtable
struct Animal {
  const struct AnimalVTable* vtable;
  const char* name;
};

// --- Dog Implementation ---
void dog_speak(struct Animal* self) { printf("%s says: Woof!\n", self->name); }
void dog_eat(struct Animal* self) { printf("%s chomps kibble.\n", self->name); }

// One single vtable created in memory for ALL dogs
const struct AnimalVTable DOG_VTABLE = {.speak = dog_speak, .eat = dog_eat};

// --- Cat Implementation ---
void cat_speak(struct Animal* self) { printf("%s says: Meow!\n", self->name); }
void cat_eat(struct Animal* self) { printf("%s nibbles fish.\n", self->name); }

// One single vtable created in memory for ALL cats
const struct AnimalVTable CAT_VTABLE = {.speak = cat_speak, .eat = cat_eat};

int main(void) {
  // Creating instances only requires pointing to the right vtable
  struct Animal buddy = {.vtable = &DOG_VTABLE, .name = "Buddy"};
  struct Animal luna = {.vtable = &CAT_VTABLE, .name = "Luna"};

  // Calling "methods" through the vtable
  buddy.vtable->speak(&buddy);
  luna.vtable->speak(&luna);

  return 0;
}
