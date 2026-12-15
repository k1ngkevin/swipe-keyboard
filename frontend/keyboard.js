const keyboard = document.getElementById("keyboard");
if (!keyboard) throw new Error("Keyboard not found");
const bounds = keyboard.getBoundingClientRect();

const keys = [...keyboard.querySelectorAll("[data-key]")].map((button) => {
  const rect = button.getBoundingClientRect();

  return {
    key: button.getAttribute("data-key"),
    x: (rect.left - bounds.left + rect.width / 2).toFixed(2),
    y: (rect.top - bounds.top + rect.height / 2).toFixed(2),
  };
});

const exportButton = document.getElementById("export-btn");
exportButton.addEventListener("click", () => {
  downloadCsv(keys);
});

function createCsv(keys) {
  const rows = keys.map((item) => `${item.key},${item.x},${item.y}`);
  return "key,x,y\n" + rows.join("\n");
}

function downloadCsv(dict) {
  const csv = createCsv(dict);
  const file = new Blob([csv], { type: "text/csv" });
  const url = URL.createObjectURL(file);

  const link = document.createElement("a");
  link.href = url;
  link.download = "keyboard.csv";
  link.click();

  URL.revokeObjectURL(url);
}
