import os, glob, json, subprocess
from gtts import gTTS

index_list = []
for db_file in sorted(glob.glob("syllabus_db/*.json")):
    with open(db_file, "r", encoding="utf-8") as f:
        topics = json.load(f)
    for item in topics:
        tid = item["id"]
        wav_path = f"sdcard/audio/{tid}.wav"
        if not os.path.exists(wav_path):
            gTTS(text=item["speech"], lang="en").save("temp.mp3")
            subprocess.run(["ffmpeg", "-y", "-i", "temp.mp3", "-ar", "16000", "-ac", "1", "-sample_fmt", "s16", wav_path], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            os.remove("temp.mp3")
        with open(f"sdcard/kssm/{tid}.json", "w", encoding="utf-8") as out:
            json.dump({"id": tid, "subject": item["subject"], "topic": item["topic"], "formula": item["formula"], "audio": f"/audio/{tid}.wav", "quiz_keywords": item["quiz_keywords"], "draw": item.get("draw", [])}, out, indent=2)
        index_list.append({"id": tid, "subject": item["subject"], "topic": item["topic"]})

with open("sdcard/kssm/index.json", "w", encoding="utf-8") as f:
    json.dump(index_list, f, indent=2)
print(f"Done! Built {len(index_list)} total KSSM topics into ./sdcard/")
