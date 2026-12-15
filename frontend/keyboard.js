const keyboard = document.getElementById("keyboard");
if (!keyboard) throw new Error("Keyboard not found");

const exportButton = document.getElementById("export-btn");
const exportSwipesButton = document.getElementById("export-swipes-btn");
const swipeStatus = document.getElementById("swipe-status");
const swipes = [];
let activeSwipe = null;

exportButton.addEventListener("click", () => {
  const bounds = keyboard.getBoundingClientRect();
  const rows = [...keyboard.querySelectorAll("[data-key]")].map((button) => {
    const rect = button.getBoundingClientRect();
    const x = rect.left - bounds.left + rect.width / 2;
    const y = rect.top - bounds.top + rect.height / 2;
    return `${button.dataset.key},${x.toFixed(2)},${y.toFixed(2)}`;
  });
  downloadCsv("keyboard.csv", "key,x,y", rows);
});

keyboard.addEventListener("pointerdown", (event) => {
  if (activeSwipe || !event.isPrimary || event.button !== 0) return;

  const bounds = keyboard.getBoundingClientRect();
  event.target.setPointerCapture(event.pointerId);
  activeSwipe = {
    pointerId: event.pointerId,
    bounds,
    points: [],
  };
  recordPoint(activeSwipe, event);
});

keyboard.addEventListener("pointermove", (event) => {
  if (activeSwipe?.pointerId !== event.pointerId) return;

  const samples = event.getCoalescedEvents?.();
  for (const sample of samples?.length ? samples : [event]) {
    recordPoint(activeSwipe, sample);
  }
});

keyboard.addEventListener("pointerup", (event) => {
  if (activeSwipe?.pointerId !== event.pointerId) return;

  recordPoint(activeSwipe, event);
  const { points } = activeSwipe;
  activeSwipe = null;

  const start = points[0];
  if (!points.some((point) => point.x !== start.x || point.y !== start.y))
    return;

  swipes.push(points);
  exportSwipesButton.disabled = false;
  swipeStatus.textContent =
    swipes.length === 1
      ? "1 swipe recorded."
      : `${swipes.length} swipes recorded.`;
});

keyboard.addEventListener("pointercancel", cancelSwipe);
keyboard.addEventListener("lostpointercapture", cancelSwipe);

exportSwipesButton.addEventListener("click", () => {
  const rows = swipes.flatMap((points) =>
    points.map(({ x, y }) => `${x.toFixed(2)},${y.toFixed(2)}`),
  );
  downloadCsv("swipes.csv", "x,y", rows);
});

function recordPoint(swipe, event) {
  swipe.points.push({
    x: event.clientX - swipe.bounds.left,
    y: event.clientY - swipe.bounds.top,
  });
}

function cancelSwipe(event) {
  if (activeSwipe?.pointerId === event.pointerId) activeSwipe = null;
}

function downloadCsv(filename, header, rows) {
  const file = new Blob([[header, ...rows].join("\n")], { type: "text/csv" });
  const url = URL.createObjectURL(file);

  const link = document.createElement("a");
  link.href = url;
  link.download = filename;
  link.click();

  setTimeout(() => URL.revokeObjectURL(url), 0);
}
