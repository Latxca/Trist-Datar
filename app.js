const demoItems = [
  { name: "Quarterly export — demo.csv", size: "2.4 MB", classification: "Internal", status: "Ready" },
  { name: "Archive sample — demo.zip", size: "18.7 MB", classification: "Confidential", status: "Ready" },
  { name: "Customer record — demo.json", size: "840 KB", classification: "Restricted", status: "Ready" }
];

const list = document.querySelector("#item-list");
const addDemo = document.querySelector("#add-demo");
const runSimulation = document.querySelector("#run-simulation");
const panel = document.querySelector("#progress-panel");
const bar = document.querySelector("#progress-bar");
const value = document.querySelector("#progress-value");
const title = document.querySelector("#progress-title");
const detail = document.querySelector("#progress-detail");

function renderItems() {
  list.innerHTML = demoItems.map(item => `
    <tr>
      <td>${item.name}</td>
      <td>${item.size}</td>
      <td>${item.classification}</td>
      <td><span class="status">${item.status}</span></td>
    </tr>
  `).join("");
}

addDemo.addEventListener("click", () => {
  demoItems.push({ name: `Temporary sample ${demoItems.length + 1}.bin`, size: "1.0 MB", classification: "Internal", status: "Ready" });
  renderItems();
});

runSimulation.addEventListener("click", () => {
  panel.hidden = false;
  runSimulation.disabled = true;
  addDemo.disabled = true;
  let progress = 0;
  const timer = window.setInterval(() => {
    progress = Math.min(progress + 10, 100);
    bar.style.width = `${progress}%`;
    value.textContent = `${progress}%`;
    detail.textContent = progress < 100 ? "Simulating zero-fill verification in memory…" : "Complete — no filesystem access was performed.";
    if (progress === 100) {
      title.textContent = "Simulation complete";
      window.clearInterval(timer);
    }
  }, 120);
});

renderItems();
