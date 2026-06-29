import ned.IdealChannel;


network JohnsonNetwork
{
    @display("bgb=600,400");

    submodules:
        nodeA: Node {
            @display("p=494,61");
        }
        nodeB: Node {
            @display("p=494,261");
        }
        nodeC: Node {
            @display("p=140,248");
        }
        nodeD: Node {

            @display("p=146,42");
        }
    connections:
        nodeA.out -->  --> nodeB.in;
        nodeB.out --> {  delay = 1000ms; } --> nodeC.in;
        nodeC.out --> {  delay = 1000ms; } --> nodeD.in;
        nodeD.out --> {  delay = 1000ms; } --> nodeA.in;
}
