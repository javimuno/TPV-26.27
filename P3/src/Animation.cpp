#include "Animation.h"

#include <istream>
#include <ostream>

Animation::Animation(int numFrames, float frameTime, bool loop)
    : numFrames(numFrames), frameTime(frameTime), loop(loop)
{
}

void Animation::update(float delta)
{
    if (finished)
        return;

    timer += delta;

    while (timer >= frameTime)
    {
        timer -= frameTime;

        if (frame < numFrames - 1)
        {
            frame++;
        }
        else if (loop)
        {
            frame = 0;
        }
        else
        {
            // Acaba el tiempo del ultimo fotograma
            finished = true;
            timer = 0.0f;
            return;
        }
    }
}

void Animation::restart()
{
    frame = 0;
    timer = 0.0f;
    finished = false;
}

void Animation::save(std::ostream& os) const
{
    os << frame << " " << timer;
}

bool Animation::load(std::istream& is)
{
    int savedFrame;
    float savedTimer;

    if (!(is >> savedFrame >> savedTimer)
        || savedFrame < 0 || savedFrame >= numFrames
        || !(savedTimer >= 0.0f && savedTimer < frameTime))
        return false;

    frame = savedFrame;
    timer = savedTimer;
    finished = false;

    return true;
}
