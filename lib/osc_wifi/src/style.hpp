#pragma once

const String style = R"rawliteral(
    <style>
        :root {
            --pastel-rose: #F4A6B8;
            --pastel-peach: #F6C58B;
            --pastel-yellow: #F5E6A8;
            --pastel-mint: #B8DDBB;
            --pastel-teal: #A8D8D8;
            --pastel-blue: #AFC8F0;
            --pastel-lavender: #C6B5E8;
            --pastel-lilac: #E0B9D8;
        }

        * {
            font-family: Poppins, Arial, Helvetica, sans-serif;
            color: white;
            text-align: left;
            background-color: #0D0D0D;
            box-sizing: border-box;
            line-height: 0.8;
        }

        h1 {
            background-color: inherit;
            font-size: 24px;
            margin: 10px;
        }

        h2 {
            background-color: inherit;
            font-size: 18px;
            margin: 10px;
            text-align: center;
        }

        p {
            margin: 10px;
            color: inherit;
        }

        i {
            color: #808080;
        }

        #serialText {
            background-color: inherit;
            flex: 1;
            min-height: 0;
            padding: 0;
            overflow-y: auto;
        }

        #serialText > .serialLine {
            padding-left: 0;
            margin-left: 0;
            padding-right: 0;
            background-color: inherit;
            overflow-wrap: anywhere;
            color: var(--pastel-mint);
        }

        input {
            width: 6ch;
            border-style: solid;
            border-width: 1px;
            border-radius: 5px;
            border-color: var(--pastel-blue);
            padding: 0;
            display: inline-block;
            vertical-align: middle;
            text-align: right;
        }

        #otaBin[hidden] {
            display: none;
        }

        input[type="number"] {
            appearance: textfield;
            -moz-appearance: textfield;
        }

        input[type="number"]::-webkit-inner-spin-button,
        input[type="number"]::-webkit-outer-spin-button {
            -webkit-appearance: none;
            margin: 0;
        }

        #jointsBox > p, #sideTitleBox > p, #serialMonitor > p,
        #quickActions > p, #terminalMonitor > p {
            background-color: inherit;
            font-size: 14px;
            margin: 0 0 10px 0;
        }

        #titleBox, #sideTitleBox, .serialButton, #jointsBox, .jointCard,
        #serialMonitor, #quickActions, #terminalMonitor, #terminal, #footer {
            border-style: dashed;
            border-width: 3px;
            border-radius: 10px;
            margin: 5px;
            padding: 10px;
        }

        body {
            display: grid;
            margin: 30px;
            width: calc(100dvw - 60px);
            min-width: 1680px;
            height: calc(100dvh - 60px);
            min-height: 800px;
            grid-template-columns: repeat(2, minmax(0, 1fr));
            grid-template-rows: minmax(0, 2fr) minmax(0, 6fr) minmax(0, 2fr) minmax(0, 6fr) minmax(0, 1fr) minmax(0, 1fr);
        }

        #titleBox{
            grid-column: 1 / 2;
            grid-row: 1 / 2;
            border-color: var(--pastel-rose);
            display: grid;
            place-items: center;
        }

        #sideTitleBox {
            grid-column: 2 / 3;
            grid-row: 1 / 2;
            border-color: var(--pastel-lilac);
            display: flex;
            flex-direction: column;
        }

        #sideTitleBox > p > i {
            margin-bottom: 0;
            padding-bottom: 0;
        }

        #serialButtonParent {
            display: flex;
            flex: 1;
            justify-content: flex-start;
            align-items: flex-end;
            padding: 0;
            margin: 0;
            overflow-y: hidden;
        }

        .serialButton {
            border-style: solid;
            border-color: var(--pastel-lilac);
            border-radius: 5px;
            padding: 5px;
            margin-left: 5px;
            margin-right: 5px;
            margin-bottom: 0;
            margin-top: 0;
            min-width: 100px;
            font-size: clamp(12px, 2dvh, 18px);
            text-align: center;
        }

        #flashOtaButton {
            cursor: pointer;
        }

        #jointsBox {
            grid-column: 1 / 2;
            grid-row: 2 / 6;
            border-color: var(--pastel-blue);
            display: flex;
            flex-direction: column;
            justify-content: flex-start;
            align-items: stretch;
            overflow-y: auto;
        }

        #jointCardsForm {
            flex: 1;
            min-height: 0;
            display: grid;
            place-items: center;
            grid-template-columns: repeat(4, minmax(0, 1fr));
            grid-template-rows: repeat(2, minmax(0, 1fr));
            place-items: stretch;
        }

        .jointCard {
            border-style: solid;
            border-color: var(--pastel-blue);
        }

        .jointCard > p {
            display: flex;
            align-items: center;
            justify-content: space-between;
        }

        .jointValue {
            font-size: inherit;
            text-align: right;
        }

        #serialMonitor {
            background-color: black;
            grid-column: 2 / 3;
            grid-row: 2 / 3;
            border-color: var(--pastel-mint);
            display: flex;
            flex-direction: column;
            min-height: 0;
            overflow: hidden;
        }

        #quickActions {
            grid-column: 2 / 3;
            grid-row: 3 / 4;
            border-color: var(--pastel-teal);
        }

        #terminalMonitor {
            background-color: black;
            grid-column: 2 / 3;
            grid-row: 4 / 5;
            border-color: var(--pastel-peach);
        }

        #terminal {
            background-color: black;
            grid-column: 2 / 3;
            grid-row: 5 / 6;
            border-color: var(--pastel-yellow);
        }

        #footer {
            grid-column: 1 / 3;
            grid-row: 6 / 7;
            border-color: var(--pastel-lavender);
            display: flex;
            justify-content: center;
            padding: 0;
        }
    </style>
)rawliteral";