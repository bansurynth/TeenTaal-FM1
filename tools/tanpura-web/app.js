const swaras = ["Sa", "re komal", "Re", "ga komal", "Ga", "Ma", "Ma tivra", "Pa", "dha komal", "Dha", "ni komal", "Ni"];
const players = new Map();
const cards = [...document.querySelectorAll(".instrument")];
const syncToggle = document.querySelector("#sync");
const engineSelect = document.querySelector("#engine");
let audioContext;

function pretty(value, digits = 2) {
  return Number(value).toLocaleString("it-IT", { maximumFractionDigits: digits });
}

function updateLabels(card) {
  const field = (name) => card.querySelector(`[name="${name}"]`);
  const values = {
    sa: `${pretty(field("sa").value, 0)} ¢`,
    "first-name": swaras[Number(field("first").value) % 12],
    jawari: `${field("jawari").value} · ${(3 + Number(field("jawari").value))} mm`,
    volume: `${field("volume").value}%`,
    length: `${pretty(field("length").value)} m`,
    ei: `${pretty(field("ei").value)}×`,
    xc_trim: `${Number(field("xc_trim").value) > 0 ? "+" : ""}${pretty(field("xc_trim").value)} mm`,
    kc: `${pretty(Number(field("kc").value) / 1000, 0)} kN/m`,
    rc: `${pretty(field("rc").value)} kg/s`,
    pluck: `${pretty(Number(field("pluck").value) * 100, 0)}%`,
    s0: `${pretty(field("s0").value)} s⁻¹`,
    s1: pretty(field("s1").value, 4),
    s3: pretty(field("s3").value, 7),
    cycle: `${pretty(Number(field("cycle").value) / 10, 1)} s`,
    radius: `${pretty(field("radius").value, 3)} mm`,
    wc: `${pretty(field("wc").value)} mm`,
    xb: `${pretty(field("xb").value)} mm`,
    wb: `${pretty(field("wb").value)} mm`,
    kb: `${pretty(Number(field("kb").value) / 1000000, 0)} MN/m`,
  };
  for (const [name, value] of Object.entries(values)) {
    const output = card.querySelector(`[data-value="${name}"]`);
    if (output) output.value = value;
  }
}

function collect(card) {
  const values = { engine: engineSelect.value, material: card.querySelector('[name="material"]').value };
  for (const name of ["sa", "first", "jawari", "volume", "length", "ei", "s0", "s1", "s3", "xc_trim", "kc", "rc", "pluck", "cycle", "radius", "wc", "xb", "wb", "kb"]) {
    values[name] = Number(card.querySelector(`[name="${name}"]`).value);
  }
  if (!card.querySelector('[name="s0_override"]').checked) values.s0 = -1;
  return values;
}

function stop(id) {
  const current = players.get(id);
  if (!current) return;
  players.delete(id);
  const now = audioContext.currentTime;
  current.gain.gain.cancelScheduledValues(now);
  current.gain.gain.setValueAtTime(current.gain.gain.value, now);
  current.gain.gain.linearRampToValueAtTime(0, now + 0.035);
  current.source.stop(now + 0.04);
  const card = document.querySelector(`[data-id="${id}"]`);
  const rendering = card.classList.contains("rendering");
  card.classList.remove("playing");
  card.querySelector("[data-stop]").disabled = true;
  card.querySelector("[data-start]").disabled = rendering;
  card.querySelector("[data-status]").textContent = rendering ? "RENDERING…" : "FERMO";
}

async function renderBuffer(card) {
  const response = await fetch("/api/render", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify(collect(card)),
  });
  if (!response.ok) {
    const error = await response.json();
    throw new Error(error.error || `Errore del renderer (${response.status}).`);
  }
  return audioContext.decodeAudioData(await response.arrayBuffer());
}

function playBuffer(card, buffer, startAt) {
  const id = card.dataset.id;
  stop(id);
  const source = audioContext.createBufferSource();
  const gain = audioContext.createGain();
  source.buffer = buffer;
  source.loop = true;
  source.connect(gain).connect(audioContext.destination);
  gain.gain.setValueAtTime(0, startAt);
  gain.gain.linearRampToValueAtTime(1, startAt + 0.04);
  source.start(startAt);
  players.set(id, { source, gain });
  card.classList.add("playing");
  card.querySelector("[data-stop]").disabled = false;
  card.querySelector("[data-status]").textContent = "IN RIPRODUZIONE";
}

async function startCards(selectedCards) {
  syncToggle.disabled = true;
  for (const card of selectedCards) {
    card.classList.add("rendering");
    card.querySelector("[data-start]").disabled = true;
    card.querySelector("[data-status]").textContent = "RENDERING…";
  }
  try {
    audioContext ||= new AudioContext();
    await audioContext.resume();
    const buffers = await Promise.all(selectedCards.map(renderBuffer));
    const startAt = audioContext.currentTime + 0.08;
    selectedCards.forEach((card, index) => playBuffer(card, buffers[index], startAt));
  } catch (error) {
    window.alert(`Render tanpura: ${error.message}`);
  } finally {
    for (const card of selectedCards) {
      card.classList.remove("rendering");
      card.querySelector("[data-start]").disabled = false;
      card.querySelector("[data-stop]").disabled = !players.has(card.dataset.id);
      card.querySelector("[data-status]").textContent = players.has(card.dataset.id) ? "IN RIPRODUZIONE" : "FERMO";
    }
    syncToggle.disabled = false;
  }
}

function updateSync() {
  const cycleA = cards[0].querySelector('[name="cycle"]');
  const cycleB = cards[1].querySelector('[name="cycle"]');
  if (syncToggle.checked) cycleB.value = cycleA.value;
  cycleB.disabled = syncToggle.checked;
  updateLabels(cards[1]);
}

function updateEngine() {
  const referenceOnly = engineSelect.value !== "dafx";
  document.querySelectorAll(".dafx-control input, .dafx-control select").forEach((control) => {
    control.disabled = referenceOnly;
  });
}

function start(card) {
  return startCards(syncToggle.checked ? cards : [card]);
}

cards.forEach((card) => {
  card.querySelectorAll("input, select").forEach((control) => {
    control.addEventListener("input", () => {
      if (syncToggle.checked && card === cards[0] && control.name === "cycle") {
        cards[1].querySelector('[name="cycle"]').value = control.value;
        updateLabels(cards[1]);
      }
      updateLabels(card);
    });
    control.addEventListener("change", () => updateLabels(card));
  });
  card.querySelector("[data-start]").addEventListener("click", () => start(card));
  card.querySelector("[data-stop]").addEventListener("click", () => stop(card.dataset.id));
  updateLabels(card);
});

engineSelect.addEventListener("change", updateEngine);
syncToggle.addEventListener("change", () => {
  updateSync();
  if (syncToggle.checked && cards.some((card) => players.has(card.dataset.id))) {
    startCards(cards);
  }
});
updateEngine();
updateSync();
