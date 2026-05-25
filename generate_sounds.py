import wave, struct, math, random

def save_wav(filename, frames, rate=44100):
    with wave.open(filename, 'w') as f:
        f.setnchannels(1)
        f.setsampwidth(2)
        f.setframerate(rate)
        f.writeframes(b''.join(struct.pack('<h', min(32767, max(-32768, int(s)))) for s in frames))

rate = 44100

frames = []
for i in range(int(0.3 * rate)):
    t = i / rate
    decay = math.exp(-t * 15)
    noise = random.uniform(-1, 1)
    tone = math.sin(2 * math.pi * 150 * t)
    frames.append((noise * 0.7 + tone * 0.3) * decay * 32767)
save_wav('normal.wav', frames)

frames = []
for i in range(int(0.6 * rate)):
    t = i / rate
    decay = math.exp(-t * 5)
    freq = 80 + 40 * t
    tone = math.sin(2 * math.pi * freq * t)
    noise = random.uniform(-1, 1) * 0.3
    frames.append((tone * 0.7 + noise) * decay * 32767)
save_wav('rocket.wav', frames)

frames = []
for i in range(int(0.2 * rate)):
    t = i / rate
    decay = math.exp(-t * 30)
    noise = random.uniform(-1, 1)
    frames.append(noise * decay * 32767)
save_wav('shotgun.wav', frames)

print("Ses dosyaları oluşturuldu!")