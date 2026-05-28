const COMMAND_URL = new URL("/transmit", "http://192.168.1.72");
COMMAND_URL.searchParams.set("addr", "f508");


const statusEl = document.getElementById("status");
const buttons = document.querySelectorAll("button[data-command]");

async function sendCommand(command) {
    statusEl.textContent = `Sending: ${command}`;

    COMMAND_URL.searchParams.set("cmd", command);

    try {
        const response = await fetch(COMMAND_URL);

        if (response.status >= 400) {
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
