#include "PetModel.h"
#include <cassert>
#include <cstdio>

int main() {
    PetModel pet;
    pet.begin(100);
    assert(pet.mood() == PetMood::Happy);
    assert(!pet.tick(10099));
    assert(pet.tick(10100));
    assert(pet.hunger().value == 80 && pet.energy().value == 77);
    assert(!pet.updateAnimation(799));
    assert(pet.updateAnimation(800) && pet.animation().bounceFrame == 1);
    assert(pet.ageMinutes(60099) == 0 && pet.ageMinutes(60100) == 1);
    pet.perform(PetAction::Feed);
    assert(pet.hunger().value == 100 && pet.energy().value == 74);
    pet.perform(PetAction::Clean);
    assert(pet.clean().value == 100);
    pet.perform(PetAction::Pet);
    assert(pet.mood() == PetMood::Love);
    pet.perform(PetAction::Sleep);
    assert(pet.energy().value == 100);
    for (int i=0; i<14; ++i) pet.perform(PetAction::Play);
    assert(pet.energy().value == 0 && pet.hunger().value == 0);
    assert(pet.mood() == PetMood::Sick);
    pet.begin(0);
    for (unsigned long i=1; i<=100; ++i) assert(pet.tick(i*10000));
    assert(pet.clean().value == 0 && pet.love().value == 0);
    assert(pet.happy().value == 0 && pet.mood() == PetMood::Sick);
    puts("PASS PetModel");
}
