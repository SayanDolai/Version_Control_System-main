import { useState, useEffect } from "react";
import BranchItem from "./BranchItem";

function BranchList() {

    const [branches, setBranches] = useState([]);

    const [currentBranch, setCurrentBranch] = useState("");

    const [newBranchName, setNewBranchName] = useState("");

    const [showCreateForm, setShowCreateForm] = useState(false);

    const [loading, setLoading] = useState(true);

    const [processing, setProcessing] = useState(false);

    const [error, setError] = useState("");


    // Fetch branches
    const fetchBranches = async () => {
    try {
        setLoading(true);
        setError("");

        const response = await fetch("/api/branches");

        if (!response.ok) {
            throw new Error("Failed to fetch branches");
        }

        const data = await response.json();

        if (!data.success) {
            throw new Error("Could not load branches");
        }

        setBranches(data.branches);

    } catch (err) {
        setError(err.message);
    } finally {
        setLoading(false);
    }
};


    useEffect(() => {

        fetchBranches();

    }, []);


    // Create branch
    const handleCreateBranch = async () => {

        const name = newBranchName.trim();

        if (!name) {
            alert("Please enter a branch name.");
            return;
        }

        try {

            setProcessing(true);

            const response = await fetch("/api/branches", {

                method: "POST",

                headers: {
                    "Content-Type": "application/json"
                },

                body: JSON.stringify({
                    name: name
                })

            });

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message || "Branch creation failed");
            }

            alert(data.message || "Branch created successfully!");

            setNewBranchName("");

            setShowCreateForm(false);

            await fetchBranches();

        }
        catch (err) {

            alert(err.message);

        }
        finally {

            setProcessing(false);

        }

    };


    // Switch branch
    const handleSwitch = async (branch) => {

        if (branch.name === currentBranch) {
            return;
        }

        const confirmed = window.confirm(
            `Switch to branch "${branch.name}"?`
        );

        if (!confirmed) return;

        try {

            setProcessing(true);

            const response = await fetch("/api/checkout", {

                method: "POST",

                headers: {
                    "Content-Type": "application/json"
                },

                body: branch.name

            });

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message || "Branch switching failed");
            }

            alert(data.message || "Branch switched successfully!");

            await fetchBranches();

        }
        catch (err) {

            alert(err.message);

        }
        finally {

            setProcessing(false);

        }

    };


    if (loading) {
        return <p>Loading branches...</p>;
    }


    if (error) {

        return (

            <div>

                <p>Error: {error}</p>

                <button onClick={fetchBranches}>
                    Retry
                </button>

            </div>

        );

    }


    return (

        <div className="branch-page">

            <div className="branch-header">

                <div>

                    <h2>Branches</h2>

                    <p>
                        Manage branches for this repository.
                    </p>

                </div>

                <button
                    className="create-branch-button"
                    onClick={() => setShowCreateForm(!showCreateForm)}
                    disabled={processing}
                >
                    + New branch
                </button>

            </div>


            {/* Create Branch Form */}

            {showCreateForm && (

                <div className="create-branch-form">

                    <input
                        type="text"
                        placeholder="Enter branch name..."
                        value={newBranchName}
                        onChange={(e) => setNewBranchName(e.target.value)}
                        disabled={processing}
                    />

                    <button
                        onClick={handleCreateBranch}
                        disabled={processing}
                    >
                        Create
                    </button>

                    <button
                        className="cancel-button"
                        onClick={() => {
                            setShowCreateForm(false);
                            setNewBranchName("");
                        }}
                        disabled={processing}
                    >
                        Cancel
                    </button>

                </div>

            )}


            {/* Branch Count */}

            <div className="branch-count">
                {branches.length} branches
            </div>


            {/* Branch List */}

            <div className="branch-list">

                {branches.length === 0 ? (

                    <p>No branches found.</p>

                ) : (

                    branches.map(branch => (

                        <BranchItem
                            key={branch.name}
                            branch={branch}
                            onSwitch={handleSwitch}
                            onDelete={() => {
                                alert("Branch deletion will be implemented next.");
                            }}
                        />

                    ))

                )}

            </div>

        </div>

    );

}

export default BranchList;