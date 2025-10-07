async function formatPayload(args) {
  var ubidots_payload = {};
  console.log(JSON.stringify(args));

  // Get RSSI and SNR variables
  var gateways = args['uplink_message']['rx_metadata'];
  for (const i in gateways) {  
    var gw = gateways[i];
    var gw_eui = gw['gateway_ids']['eui'];
    var gw_id = gw['gateway_ids']['gateway_id'];
    
    ubidots_payload['rssi-' + gw_id] = {
      "value": gw['rssi'],
      "context": {
        "channel_index": gw['channel_index'],
        "channel_rssi": gw['channel_rssi'],
        "gw_eui": gw_eui,
        "gw_id": gw_id,
        "uplink_token": gw['uplink_token']
      }
    };
    ubidots_payload['snr-' + gw_id] = gw['snr'];
  }
  
  // Get Fcnt and Port
  ubidots_payload['f_cnt'] = args['uplink_message']['f_cnt'];
  ubidots_payload['f_port'] = args['uplink_message']['f_port'];
  
  // Uplink timestamp
  ubidots_payload['timestamp'] = new Date(args['uplink_message']['received_at']).getTime(); 
  
  // Decode frm_payload
  let bytes = Buffer.from(args['uplink_message']['frm_payload'], 'base64');
  var decoded_payload = decodeUplink(bytes)['data'];
  
  Object.assign(ubidots_payload, decoded_payload);
  return ubidots_payload;
}

function decodeUplink(bytes) {
  var decoded = {};

  // Convert base64-decoded bytes into ASCII string
  let strPayload = Buffer.from(bytes).toString("ascii"); // e.g., "0670"
  
  // Convert string to integer
  decoded.value = parseInt(strPayload, 10); // e.g., 670
  
  return { "data": decoded };
}

module.exports = { formatPayload };