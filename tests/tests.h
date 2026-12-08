#pragma once

class Tests {
public:
    static void runAll();

private:
    static void testEvent();
    static void testValidator();
    static void testEventRepository();
    static void testUserRepository();
    static void testServicesAndUndoRedo();
};
