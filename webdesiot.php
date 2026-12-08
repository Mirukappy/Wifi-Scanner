<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>WifiScanner Dashboard</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            margin: 0;
            padding: 0;
            background-color: #f8f9fa;
            display: flex;
            flex-direction: column;
            align-items: center;
        }
        .dashboard {
            padding: 20px;
            text-align: center;
        }
        .header {
            display: flex;
            align-items: center;
            justify-content: space-between;
            padding: 10px 20px;
            background-color: #ffffff;
            box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
            width: 100%;
        }
        .header h1 {
            font-size: 1.5rem;
            margin: 0;
        }
        .section {
            display: flex;
            justify-content: center;
            gap: 20px;
            margin-bottom: 20px;
        }
        .card {
            display: inline-block;
            background: white;
            border-radius: 8px;
            box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.1);
            padding: 20px;
            text-align: center;
            width: 200px;
        }
        .toggle {
            display: flex;
            justify-content: center;
            margin: 20px 0;
        }
        .toggle input[type="checkbox"] {
            width: 50px;
            height: 25px;
            -webkit-appearance: none;
            background-color: #ddd;
            outline: none;
            border-radius: 15px;
            position: relative;
            cursor: pointer;
            transition: background-color 0.2s;
        }
        .toggle input[type="checkbox"]:checked {
            background-color: #4CAF50;
        }
        .toggle input[type="checkbox"]:before {
            content: '';
            position: absolute;
            width: 20px;
            height: 20px;
            border-radius: 50%;
            background-color: white;
            top: 2.5px;
            left: 2.5px;
            transition: transform 0.2s;
        }
        .toggle input[type="checkbox"]:checked:before {
            transform: translateX(25px);
        }
        .circular {
            margin: 10px auto;
            width: 100px;
            height: 100px;
            border-radius: 50%;
            border: 8px solid #ddd;
            position: relative;
            background: white;
        }
        .circular span {
            position: absolute;
            top: 50%;
            left: 50%;
            transform: translate(-50%, -50%);
            font-size: 1rem;
        }
        .footer {
            text-align: center;
            padding: 10px;
            margin-top: 20px;
            background: #f1f1f1;
            color: #555;
            font-size: 0.9rem;
            width: 100%;
        }
    </style>
</head>
<body>
    <div class="dashboard">
        <div class="header">
            <h1>WifiScanner Dashboard</h1>
            <div>
                <span>Device Name: <strong>Online</strong></span>
            </div>
        </div>

        <div class="toggle">
            <label>
                WifiScanner:
                <input type="checkbox">
            </label>
        </div>

        <div class="section">
            <div class="card" style="background-color: #f8d7da;">
                <h3>Longitude</h3>
                <p><strong>106°</strong></p>
            </div>
            <div class="card" style="background-color: #d1c4e9;">
                <h3>Latitude</h3>
                <p><strong>-139°</strong></p>
            </div>
        </div>

        <div class="section">
            <div class="card" style="background-color: #ffcccb;">
                <h3>RSSI Access Point 1</h3>
                <p><strong>-129 dBm</strong></p>
            </div>
            <div class="card" style="background-color: #c8e6c9;">
                <h3>RSSI Access Point 2</h3>
                <p><strong>-104 dBm</strong></p>
            </div>
            <div class="card" style="background-color: #bbdefb;">
                <h3>RSSI Access Point 3</h3>
                <p><strong>-991 dBm</strong></p>
            </div>
        </div>

        <div class="section">
            <div class="card">
                <div class="circular" style="border-color: #f8d7da;">
                    <span>365 m</span>
                </div>
                <h3>Real Distance AP1</h3>
            </div>

            <div class="card">
                <div class="circular" style="border-color: #d1c4e9;">
                    <span>394 m</span>
                </div>
                <h3>Real Distance AP2</h3>
            </div>

            <div class="card">
                <div class="circular" style="border-color: #ffcccb;">
                    <span>104 m</span>
                </div>
                <h3>Real Distance AP3</h3>
            </div>
        </div>

    </div>

    <div class="footer">
        &copy; 2024 WifiScanner Dashboard
    </div>
</body>
</html>
