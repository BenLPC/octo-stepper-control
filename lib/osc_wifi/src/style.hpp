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
        }

        i {
            color: #808080;
        }

        a {
            color: inherit;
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
            padding: 1px;
        }

        #jointsBox > p, #sideTitleBox > p, #serialMonitor > p,
        #quickActions > p, #terminalMonitor > p {
            background-color: inherit;
            font-size: 14px;
            margin: 0 0 10px 0;
        }

        #titleBox, #sideTitleBox, #jointsBox, .jointCard, #serialMonitor,
        #quickActions, #terminalMonitor, #terminal, #footer {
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
        }

        #jointsBox {
            grid-column: 1 / 2;
            grid-row: 2 / 6;
            border-color: var(--pastel-blue);
            display: flex;
            flex-direction: column;
            justify-content: flex-start;
            align-items: stretch;
            overflow-y: auto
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

        #serialMonitor {
            background-color: black;
            grid-column: 2 / 3;
            grid-row: 2 / 3;
            border-color: var(--pastel-mint);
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