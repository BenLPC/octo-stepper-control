#pragma once

const String script = R"rawliteral(
<script>
    async function updateTargetRotations() {
        const targetInputs = [
            "joint1TargetRotation", "joint2TargetRotation",
            "joint3TargetRotation", "joint4TargetRotation",
            "joint5TargetRotation", "joint6TargetRotation",
            "joint7TargetRotation", "joint8TargetRotation"
        ].map(id => document.getElementById(id));

        for (const input of targetInputs) {
            if (!input.checkValidity()) {
                input.reportValidity();
                return;
            }
        }

        const message1 = document.getElementById("joint1TargetRotation").value;
        const message2 = document.getElementById("joint2TargetRotation").value;
        const message3 = document.getElementById("joint3TargetRotation").value;
        const message4 = document.getElementById("joint4TargetRotation").value;
        const message5 = document.getElementById("joint5TargetRotation").value;
        const message6 = document.getElementById("joint6TargetRotation").value;
        const message7 = document.getElementById("joint7TargetRotation").value;
        const message8 = document.getElementById("joint8TargetRotation").value;

        const response = await fetch("/submit", {
            method: "POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: "joint1TargetRotation=" + encodeURIComponent(message1)
            + "&joint2TargetRotation=" + encodeURIComponent(message2)
            + "&joint3TargetRotation=" + encodeURIComponent(message3)
            + "&joint4TargetRotation=" + encodeURIComponent(message4)
            + "&joint5TargetRotation=" + encodeURIComponent(message5)
            + "&joint6TargetRotation=" + encodeURIComponent(message6)
            + "&joint7TargetRotation=" + encodeURIComponent(message7)
            + "&joint8TargetRotation=" + encodeURIComponent(message8)
        });

        if (!response.ok) {
            console.error("Submission failed:", response.status);
        }
    }

    async function pingSerial() {
        try {
            const response = await fetch("/ping", { method: "POST" });
            if (!response.ok) throw new Error(`Ping failed (${response.status}).`);
        } catch (error) {
            await logSerialMessage(error.message);
        }
    }

    async function logSerialMessage(message) {
        try {
            const response = await fetch("/serial-message", {
                method: "POST",
                headers: { "Content-Type": "application/x-www-form-urlencoded" },
                body: "message=" + encodeURIComponent(message.slice(0, 256))
            });
            if (!response.ok) {
                throw new Error(`Serial monitor request failed (${response.status}).`);
            }
        } catch (error) {
            console.error("Could not write to serial monitor:", error);
        }
    }

    function chooseOtaBin() {
        document.getElementById("otaBin").click();
    }

    function otaBinSelected() {
        const fileInput = document.getElementById("otaBin");
        const flashButton = document.getElementById("flashOtaButton");
        const file = fileInput.files[0];

        flashButton.disabled = !file;
        if (file) logSerialMessage(`Selected: ${file.name.slice(0, 240)}`);
    }

    async function flashOta() {
        const fileInput = document.getElementById("otaBin");
        const flashButton = document.getElementById("flashOtaButton");
        const file = fileInput.files[0];

        if (!file) {
            await logSerialMessage("Choose a firmware .bin file first.");
            return;
        }
        if (!file.name.toLowerCase().endsWith(".bin")) {
            await logSerialMessage("Choose a firmware .bin file.");
            return;
        }

        const password = window.prompt("Enter the OTA password:");
        if (password === null) return;

        const formData = new FormData();
        formData.append("firmware", file, file.name);
        flashButton.disabled = true;
        await logSerialMessage(`Uploading firmware: ${file.name.slice(0, 230)}`);

        try {
            const authorization = btoa(`ota:${password}`);
            const response = await fetch("/update", {
                method: "POST",
                headers: { "Authorization": `Basic ${authorization}` },
                body: formData
            });
            if (!response.ok) flashButton.disabled = false;
        } catch (error) {
            await logSerialMessage(`Firmware upload failed: ${error.message}`);
            flashButton.disabled = false;
        }
    }

    async function refreshStatus() {
        const response = await fetch("/status");
        if (!response.ok) throw new Error(`Status request failed: ${response.status}`);

        const { joints } = await response.json();
        for (const joint of joints) {
            document.querySelector(
                `.rotation[data-joint="${joint.name}"]`
            ).textContent = joint.rotation;

            document.querySelector(
                `.position[data-joint="${joint.name}"]`
            ).textContent = joint.position;
        }
    }

    async function refreshSerial() {
        const response = await fetch("/serial");
        if (!response.ok) throw new Error(`Serial request failed: ${response.status}`);

        const { lines } = await response.json();
        const serialText = document.getElementById("serialText");
        serialText.replaceChildren();

        for (const line of lines) {
            const paragraph = document.createElement("p");
            paragraph.className = "serialLine";
            paragraph.textContent = line;
            serialText.appendChild(paragraph);
        }
    }

    refreshStatus();
    refreshSerial();
    setInterval(refreshStatus, 1000);
    setInterval(refreshSerial, 1000);
</script>
)rawliteral";