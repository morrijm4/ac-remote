const COMMAND_ENDPOINT = "/api/ac/command";
const statusEl = document.getElementById("status");
const buttons = document.querySelectorAll("button[data-command]");

async function sendCommand(command) {
  statusEl.textContent = `Sending: ${command}`;

  try {
    const response = await fetch(COMMAND_ENDPOINT, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ command })
    });

    if (!response.ok) {
      throw new Error(`HTTP ${response.status}`);
    }

    statusEl.textContent = `Sent: ${command}`;
  } catch (error) {
    statusEl.textContent = `Failed: ${command} (${error.message})`;
  }
}

buttons.forEach((button) => {
  button.addEventListener("click", () => {
    const command = button.dataset.command;
    sendCommand(command);
  });
});
