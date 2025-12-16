const WS_URL = "ws://192.168.4.1:81";

let ws;
let lastPCM = null;
let scrollOfset = 0;
const canvas = document.getElementById("waveform");
const ctx = canvas.getContext("2d");
const statusEl = document.getElementById("status");
const btnStart = document.getElementById("btnStart");

btnStart.onclick = () => {
    initWS();
    drawScope(); // 🔥 MUY IMPORTANTE
};

function initWS() {
    ws = new WebSocket(WS_URL);
    ws.binaryType = "arraybuffer";

    ws.onopen = () => {
        statusEl.innerText = "Conectado al ESP32";
        statusEl.style.color = "#0f0";
    };

    ws.onclose = () => {
        statusEl.innerText = "Desconectado";
        statusEl.style.color = "#f00";
    };

    ws.onmessage = (event) => {
        if (!(event.data instanceof ArrayBuffer)) return;

        lastPCM = new Int16Array(event.data);

        // DEBUG REAL
        console.log(lastPCM[0], lastPCM[1], lastPCM[2]);
    };
}

function drawScope() {
    requestAnimationFrame(drawScope);

    ctx.fillStyle = "#000";
    ctx.fillRect(0, 0, canvas.width, canvas.height);

    if (!lastPCM) return;

    ctx.strokeStyle = "#00ff88";
    ctx.lineWidth = 2;
    ctx.beginPath();

    const mid = canvas.height / 2;
    const scale = mid / 3000; // 🔧 AJUSTE VISUAL

    const step = Math.max(1, Math.floor(lastPCM.length / canvas.width));
    let x = 0;

    for (let i = 0; i < lastPCM.length; i += step) {
        const y = mid - lastPCM[i] * scale;

        if (x === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);

        x++;
    }

    ctx.stroke();
}
