void car_voice_update();
void engine_sound_stop();

void stop_car_sound(int car)
{
    int pitch;

    engine_sound_stop(car + 0x848);
    engine_sound_stop(car + 0x870);
    pitch = 0x1000;
    car_voice_update(car + 0x8ac, 0x15, 0, 0x40, 0, pitch);
    car_voice_update(car + 0x8ad, 0x18, 0, 0x40, 0, pitch);
}
