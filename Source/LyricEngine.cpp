#include "LyricEngine.h"

juce::Array<LyricEngine::Result> LyricEngine::generate(
    const juce::String& line, const juce::String& style,
    const juce::String& language) const
{
    juce::Array<Result> results;
    const auto clean = line.trim();
    if (clean.isEmpty())
    {
        results.add({ "Введи строку — FLOWSTATE подберёт варианты.", "Подсказка" });
        return results;
    }

    // MVP fallback: contextual writing prompts, not a full phonetic rhyme engine.
    // Later iterations will add syllable/stress analysis and backend-generated candidates.
    results.add({ clean + " — и город запомнит мой след", "Образ / " + style });
    results.add({ clean + " — между строк оставляю ответ", "Метафора" });
    results.add({ clean + " — no sleep, пока не найду свой свет", "RU + EN" });
    results.add({ clean + " — мой голос звучит громче стен", "Продолжение" });

    if (language.containsIgnoreCase("смеш"))
        results.add({ clean + " — same vibe, новый уровень сцен", "Mixed slang" });

    if (mode == Mode::Hybrid)
        results.add({ "HYBRID: локальные идеи готовы; облачная генерация подключается через Backend API.", "Статус" });

    return results;
}
